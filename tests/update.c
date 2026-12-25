#include <assert.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
static int failMove;
static int moveFile(const char *from,const char *to){
 if(failMove&&!strcmp(from,"Tube-U.wuhb.part"))return -1;
 return rename(from,to);
}
#define MOVE moveFile
#include "../source/update.c"
static void seed(void){
 FILE *f=fopen(APP,"wb");assert(f);fputs("WUHBold",f);assert(!fclose(f));
}
static void old(const char *path){
 char x[9]={0};FILE *f=fopen(path,"rb");assert(f);
 assert(fread(x,1,8,f)==7&&!strcmp(x,"WUHBold"));fclose(f);
}
static void waitRequest(void){
 while(easy){updateTick();usleep(10000);}
 puts(updateStatus());
}
int main(int argc,char **argv){
 char root[]="/tmp/tube-test-XXXXXX";
 assert(mkdtemp(root)&&!chdir(root));
 assert(parseTag(PREFIX "25-2")&&newer(25,1)&&!newer(26,1)&&!newer(25,2));
 assert(!parseTag(PREFIX "12-1/extra")&&!parseTag(PREFIX "0-1")&&!parseTag(PREFIX "3-1234567890")&&!parseTag("bad"));
 seed();
 if(argc>1){
  updateStart();waitRequest();assert(phase==READY);updatePress();waitRequest();
  assert(phase==INSTALLED&&isApp(APP));old(BACK);
 }else{
  updateStart();assert(phase==LOOKUP);updatePress();assert(strstr(status,"en cours"));updateCancel();assert(!easy&&phase==IDLE);old(APP);
  updatePress();assert(phase==LOOKUP&&requests==2);updateCancel();
  limit=used=0;assert(!receive("x",1,1,NULL));
  data=calloc(1,0x5000);assert(data);used=78;assert(!readSum());
  used=0x5000;memcpy(data,"WUHB",4);
  unsigned char d[32];CC_SHA256(data,(CC_LONG)used,d);
  for(int i=0;i<32;i++)snprintf(expected+i*2,3,"%02x",d[i]);
  data[9]=1;install();old(APP);data[9]=0;
  used--;install();old(APP);used++;
  failMove=1;install();old(APP);assert(access(STAGE,F_OK));
  failMove=0;install();assert(phase==INSTALLED&&isApp(APP));old(BACK);
 }
 updateShutdown();remove(APP);remove(BACK);assert(!chdir("/"));assert(!rmdir(root));
 puts("OK");
}
