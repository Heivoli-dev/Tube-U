#pragma once
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#define LIMIT 36
static const char keys[]="AZERTYUIOPQSDFGHJKLMWXCVBN-_.'1234567890";
typedef struct { char text[LIMIT+1]; unsigned pos; bool upper; } Input;
static int hit(int x,int y){
 if(x<27||x>=827||y<110||y>=420)return -1;
 if(y>=358)return (x-27)/160+40;
 return (y-110)/62*10+(x-27)/80;
}
static void edit(Input *q,int k){
 size_t n=strlen(q->text);
 if(k==41){if(n) q->text[n-1]=0;return;}
 if(k==42){q->upper=!q->upper;return;}
 if(k<0||k>40||n>=LIMIT)return;
 char c=k==40?' ':keys[k];
 if(!q->upper && c>='A'&&c<='Z')c+='a'-'A';
 q->text[n]=c;q->text[n+1]=0;
}
static bool urlFor(const char *text,int action,char out[256]){
 if(action==44){
  if(strlen(text)!=11||strspn(text,"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")!=11)return false;
  snprintf(out,256,"https://www.youtube.com/watch?v=%s",text);return true;
 }
 if(strlen(text)>LIMIT)return false;
 if(!*text){strcpy(out,"https://m.youtube.com/");return true;}
 strcpy(out,"https://m.youtube.com/results?search_query=");
 for(const unsigned char *p=(const unsigned char*)text;*p;p++){
  char *dst=out+strlen(out);
  if((*p>='A'&&*p<='Z')||(*p>='a'&&*p<='z')||(*p>='0'&&*p<='9')){dst[0]=*p;dst[1]=0;}
  else snprintf(dst,4,"%%%02X",*p);
 }
 return true;
}
