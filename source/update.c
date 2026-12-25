#include "update.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <curl/curl.h>
#ifdef __WIIU__
#include <mbedtls/sha256.h>
#include "roots.h"
#define APP "fs:/vol/external01/wiiu/apps/Tube-U/Tube-U.wuhb"
#else
#include <CommonCrypto/CommonDigest.h>
#define APP "Tube-U.wuhb"
#endif
#define STAGE APP ".part"
#define BACK APP ".bak"
#define BASE "https://github.com/Heivoli-dev/Tube-U/releases/"
#define PREFIX BASE "tag/build-"
#define MAX_BYTES (12u*1024*1024)
#ifndef BUILD_NUM
#define BUILD_NUM 0
#define BUILD_TRY 0
#endif
static enum {IDLE,LOOKUP,READY,CHECKSUM,DOWNLOAD,INSTALLED} phase;
static CURLM *multi;
static CURL *easy;
static unsigned version,attempt;
static unsigned char *data;
static size_t used,limit;
static char expected[65],status[96]="L  Verifier les mises a jour";
static bool initialized;
static unsigned requests;
static bool number(const char **s,unsigned *out){
 unsigned n=0;
 if(**s<'1'||**s>'9')return false;
 while(**s>='0'&&**s<='9'){
  if(n>99999999)return false;
  n=n*10+(*(*s)++-'0');
 }
 *out=n;return true;
}
static bool parseTag(const char *s){
 if(!s||strncmp(s,PREFIX,strlen(PREFIX)))return false;
 s+=strlen(PREFIX);
 return number(&s,&version)&&*s++=='-'&&number(&s,&attempt)&&!*s;
}
static bool newer(unsigned n,unsigned a){
 return version>n||(version==n&&attempt>a);
}
static bool readSum(void){
 if(used!=78||memcmp(data+64,"  Tube-U.wuhb\n",14))return false;
 memcpy(expected,data,64);expected[64]=0;
 return strspn(expected,"0123456789abcdef")==64;
}
static bool valid(const unsigned char *buf,size_t len){
 if(len<0x5000||len>MAX_BYTES||memcmp(buf,"WUHB",4))return false;
 unsigned char digest[32];char hex[65];
#ifdef __WIIU__
 if(mbedtls_sha256_ret(buf,len,digest,0))return false;
#else
 CC_SHA256(buf,(CC_LONG)len,digest);
#endif
 for(int i=0;i<32;i++)snprintf(hex+i*2,3,"%02x",digest[i]);
 return !strcmp(hex,expected);
}
static bool isApp(const char *path){
 FILE *fp=fopen(path,"rb");if(!fp)return false;
 char magic[4];bool ok=fread(magic,1,4,fp)==4&&!memcmp(magic,"WUHB",4);
 fclose(fp);return ok;
}
#ifndef MOVE
#define MOVE rename
#endif
static const char *install(void){
 if(!valid(data,used))return "Fichier invalide. MAJ refusee.";
 if(!isApp(APP))return "SD : verifier wiiu/apps/Tube-U/";
 FILE *f=fopen(STAGE,"wb");if(!f)return "SD inaccessible ou verrouillee";
 bool ok=fwrite(data,1,used,f)==used;
 if(fclose(f))ok=false;
 if(ok){
  f=fopen(STAGE,"rb");
  ok=f&&fread(data,1,used,f)==used&&fgetc(f)==EOF&&!ferror(f)&&valid(data,used);
  if(f)fclose(f);
 }
 if(!ok){remove(STAGE);return "Erreur SD. Version conservee.";}
 if(isApp(BACK)&&remove(BACK)){remove(STAGE);return "Sauvegarde SD impossible";}
 if(MOVE(APP,BACK)){remove(STAGE);return "Echec sauvegarde. MAJ annulee.";}
 if(MOVE(STAGE,APP)){
  if(MOVE(BACK,APP))return "SD : restaurer Tube-U.wuhb.bak";
  remove(STAGE);return "Echec. Version restauree.";
 }
 phase=INSTALLED;return "MAJ installee. Ferme et relance Tube U.";
}
static size_t receive(char *p,size_t size,size_t count,void *ctx){
 (void)ctx;
 if(!size||count>(limit-used)/size)return 0;
 size_t n=size*count;
 memcpy(data+used,p,n);used+=n;return n;
}
static void closeRequest(void){
 if(easy){if(multi)curl_multi_remove_handle(multi,easy);curl_easy_cleanup(easy);easy=NULL;}
 free(data);data=NULL;used=0;
}
static void end(const char *text){
 closeRequest();if(phase!=INSTALLED)phase=IDLE;
 snprintf(status,sizeof status,"%s",text);
}
#define OPT(key,value) do{if(curl_easy_setopt(easy,key,value)!=CURLE_OK)goto fail;}while(0)
static void begin(int step){
 closeRequest();phase=step;
 if(!initialized)initialized=curl_global_init(CURL_GLOBAL_DEFAULT)==CURLE_OK;
 if(!initialized)goto fail;
 if(!multi)multi=curl_multi_init();
 easy=curl_easy_init();limit=step==DOWNLOAD?MAX_BYTES:256;
 data=malloc(limit);
 if(!easy||!multi||!data)goto fail;
 char url[256];
 if(step==LOOKUP){
  strcpy(url,BASE "latest");OPT(CURLOPT_NOBODY,1L);
  snprintf(status,sizeof status,"Verification #%u...  R Annuler",++requests);
 }else{
  snprintf(url,sizeof url,BASE "download/build-%u-%u/%s",version,attempt,step==CHECKSUM?"SHA256SUMS":"Tube-U.wuhb");
  OPT(CURLOPT_FOLLOWLOCATION,1L);OPT(CURLOPT_MAXREDIRS,4L);
  strcpy(status,"Telechargement...  R Annuler");
 }
 OPT(CURLOPT_URL,url);OPT(CURLOPT_REDIR_PROTOCOLS_STR,"https");
 OPT(CURLOPT_USERAGENT,"Tube-U/Aroma");OPT(CURLOPT_NOSIGNAL,1L);
 OPT(CURLOPT_CONNECTTIMEOUT,10L);OPT(CURLOPT_TIMEOUT,step==DOWNLOAD?90L:20L);
 OPT(CURLOPT_FAILONERROR,1L);OPT(CURLOPT_WRITEFUNCTION,receive);
 OPT(CURLOPT_SSL_VERIFYPEER,1L);OPT(CURLOPT_SSL_VERIFYHOST,2L);
#ifdef __WIIU__
 struct curl_blob roots={(void *)ca_pem,sizeof ca_pem,CURL_BLOB_COPY};
 OPT(CURLOPT_CAINFO_BLOB,&roots);
#endif
 if(curl_multi_add_handle(multi,easy)==CURLM_OK)return;
fail:
 end("MAJ indisponible. L Reessayer");
}
void updateTick(void){
 if(!easy)return;
 int running=0,remaining=0;
 if(curl_multi_perform(multi,&running)!=CURLM_OK){end("Erreur reseau. L Reessayer");return;}
 if(running){
  if(phase==DOWNLOAD)snprintf(status,sizeof status,"MAJ : %u Ko   R Annuler",(unsigned)(used/1024));
  return;
 }
 CURLMsg *msg=curl_multi_info_read(multi,&remaining);long code=0;
 curl_easy_getinfo(easy,CURLINFO_RESPONSE_CODE,&code);
 if(!msg||msg->msg!=CURLMSG_DONE){end("Reponse absente. L Reessayer");return;}
 if(msg->data.result!=CURLE_OK){
  char error[80];
  snprintf(error,sizeof error,"Essai %u : reseau %d / HTTP %ld   L Reessayer",requests,(int)msg->data.result,code);
  end(error);return;
 }
 if(phase==LOOKUP){
  char *url=NULL;curl_easy_getinfo(easy,CURLINFO_REDIRECT_URL,&url);
  if(code!=302||!parseTag(url)){end("Version inconnue. L Reessayer");return;}
  if(!newer(BUILD_NUM,BUILD_TRY)){end("A jour   L Verifier");return;}
  closeRequest();phase=READY;
  snprintf(status,sizeof status,"MAJ %u.%u   L Installer   R Ignorer",version,attempt);
 }else if(code!=200)end("Reponse invalide. L Reessayer");
 else if(phase==CHECKSUM){
  if(!readSum())end("Empreinte invalide. MAJ refusee.");
  else begin(DOWNLOAD);
 }else end(install());
}
void updateStart(void){if(phase==IDLE)begin(LOOKUP);}
void updatePress(void){
 if(phase==READY)begin(CHECKSUM);
 else if(phase==LOOKUP)strcpy(status,"Verification en cours. R Annuler");
 else if(phase==IDLE)updateStart();
 else if(phase==INSTALLED)strcpy(status,"Deja installee. Ferme et relance Tube U.");
 else strcpy(status,"Telechargement en cours. R Annuler");
}
void updateCancel(void){if(easy||phase==READY)end("MAJ annulee. L Verifier");}
const char *updateStatus(void){return status;}
void updateShutdown(void){
 closeRequest();if(multi)curl_multi_cleanup(multi);
 multi=NULL;if(initialized)curl_global_cleanup();initialized=false;
}
