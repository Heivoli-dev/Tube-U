#pragma once
#include "tube.h"
#include "art.h"
#include <stdint.h>
static const char *titles[]={"Big Buck Bunny","Sintel","Tears of Steel"};
static const char *ids[]={"aqz-KE-bpKQ","eRsGyueVLvQ","R6MlUcmOul8"};
static const char *topics[]={"Jeux video","Animation","Sciences"};
static const unsigned char *photos[]={film0,film1,film2};
static uint32_t frame[480][854];
static int focus=3;
static bool typing;
static Input input;
static const char *notice="";
#define WHITE 0xf7f7f7ffu
#define RED 0xd62224ffu
#define GREY 0xb9b9b9ffu
static void box(int x,int y,int w,int h,uint32_t c){
 for(int j=y;j<y+h&&j<480;j++)for(int i=x;i<x+w&&i<854;i++)
  if(i>=0&&j>=0)frame[j][i]=c;
}
static int glyph(unsigned char c,int size){
 const int sizes[]={14,16,17,18,19,20,22,24,26};
 int n=0;while(n<8&&sizes[n]!=size)n++;
 return n*95+(c>=32&&c<=126?c-32:31);
}
static int widthOf(const char *p,int size){
 int w=0;while(*p)w+=adv[glyph(*p++,size)];return w;
}
static void textAt(int x,int y,int size,unsigned c,const char *p){
 int offset=0;
 while(*p){
  int g=glyph(*p++,size),left=x+offset;
  for(int j=0;j<36;j++)for(int i=0;i<32;i++){
   int u=left+i,v=y+j;
   if(u<0||u>=854||v<0||v>=480)continue;
   unsigned a=glyphs[(36*g+j)*32+i];
   if(!a)continue;
   unsigned bg=frame[v][u],r=255;
   for(int b=8;b<=24;b+=8)r|=((((bg>>b)&255)*(255-a)+((c>>b)&255)*a)/255)<<b;
   frame[v][u]=r;
  }
  offset+=adv[g];
 }
}
static void center(int x,int y,int size,unsigned c,const char *p){
 textAt(x-widthOf(p,size)/2,y-size*7/10,size,c,p);
}
static bool quitAction(bool keyboard,bool minus,bool tap,int x,int y){
 return !keyboard&&(minus||(tap&&x>=10&&x<141&&y>=356&&y<412));
}
static int homeHit(int x,int y){
 if(x>=0&&x<151&&y>=81&&y<231)return (y-81)/50;
 if(x>=171&&x<843){
  int k=(x-171)/224;
  if((x-171)%224<212){
   if(y>=124&&y<293)return k+3;
   if(y>=345&&y<411)return k+6;
  }
 }
 return -1;
}
static void moveHome(int dx,int dy){
 if(focus<3){if(dx>0)focus=focus==2?6:3;else focus=(focus+dy+3)%3;}
 else if(dx<0&&focus%3==0)focus=focus==3?0:2;
 else if(dx)focus=focus/3*3+(focus%3+dx+3)%3;
 else if(dy)focus=focus>=6?focus-3:focus+3;
}
static void moveCursor(int dx,int dy){
 int i=input.pos,row=i/10,col=i%10,n=row==4?5:10;
 if(dx<0)col=(col+n-1)%n;
 if(dx>0)col=(col+1)%n;
 int next=(row+5+dy)%5;
 if(row!=next){if(row==4)col*=2;if(next==4)col/=2;}
 input.pos=next*10+col;
}
static void render(bool pad,const char *status){
 box(0,0,854,480,0x191919ff);
 box(0,0,854,62,0x0d0d0dff);
 box(0,60,854,2,RED);
 box(19,15,48,31,RED);
 for(int i=0;i<15;i++)box(37+i,21+i*2/3,1,20-2*(i*2/3),WHITE);
 textAt(76,11,26,WHITE,"Tube");textAt(151,11,26,0x28b7e5ff,"U");
 textAt(829-widthOf(status,16),19,16,GREY,status);
 if(typing&&pad){
  box(27,66,796,38,0x363636ff);
  textAt(38,70,19,WHITE,input.text[0]?input.text:"Titre ou identifiant video");
  const char *actions[]={"Espace","Effacer",input.upper?"abc":"ABC","Chercher","Lire ID"};
  for(int k=0;k<45;k++){
   int row=k/10,w=row==4?160:80,x=27+(k%10)*w,y=110+62*row;
   box(x,y,w-5,56,input.pos==(unsigned)k?RED:k>=43?0x455158ff:0x353535ff);
   char ch[2]={0};
   if(k<40){ch[0]=keys[k];if(!input.upper&&k<26)ch[0]+=32;}
   center(x+(w-5)/2,y+28,k<40?24:19,WHITE,k<40?ch:actions[k-40]);
  }
 }else{
  box(0,62,151,370,0x242424ff);
  const char *nav[]={"Rechercher","YouTube","Explorer"};
  for(int i=0;i<3;i++){
   if(focus==i&&!typing)box(0,81+50*i,151,50,RED);
   textAt(17,94+50*i,18,WHITE,nav[i]);
  }
  box(10,356,131,56,0x393939ff);
  center(75,384,18,WHITE,"-  Quitter");
  textAt(171,75,22,WHITE,"Courts metrages");
  textAt(823-widthOf("BLENDER",14),82,14,GREY,"BLENDER");
  for(int k=0;k<3;k++){
   int x=171+224*k;
   if(focus==3+k&&!typing)box(x-4,120,220,174,RED);
   const unsigned char *p=photos[k];
   for(int y=124;y<243;y++)for(int i=x;i<x+212;i++,p+=3)
    frame[y][i]=((uint32_t)p[0]<<24)|(p[1]<<16)|(p[2]<<8)|255;
   box(x,243,212,47,0x303030ff);
   textAt(x+10,253,18,WHITE,titles[k]);
   box(x,345,212,66,focus==6+k&&!typing?RED:0x303030ff);
   center(x+106,378,19,WHITE,topics[k]);
  }
  textAt(171,304,20,WHITE,"Explorer sur YouTube");
 }
 box(0,432,854,48,0x0d0d0dff);
 const char *help=typing?(pad?"B  Retour      X  Espace      Y  Maj.      +  Chercher":"Recherche sur le GamePad"):"A  Ouvrir     X  Rechercher     L  Mise a jour     R  Annuler MAJ";
 center(427,456,17,WHITE,*notice?notice:help);
}
