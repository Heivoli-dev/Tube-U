#include <coreinit/cache.h>
#include <coreinit/screen.h>
#include <coreinit/thread.h>
#include <coreinit/time.h>
#include <malloc.h>
#include <proc_ui/procui.h>
#include <sysapp/switch.h>
#include <vpad/input.h>
#include <whb/proc.h>
#include "tube.h"
#include "update.h"

static void *buffers[2];
static Input input;
static char url[256];
static SysAppBrowserArgs args;
static const char *notice="A  Saisir    B  Effacer    +  Rechercher";
static void box(int s,int x,int y,int w,int h,unsigned color){
 for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)OSScreenPutPixelEx(s,i,j,color);
}
static void draw(int s){
 OSScreenClearBufferEx(s,0x0b162aff);
 box(s,27,15,120,40,0xcd203aff);
 OSScreenPutFontEx(s,3,1,"Tube U");
 OSScreenPutFontEx(s,11,1,updateStatus());
 box(s,27,60,800,44,0x18304bff);
 box(s,27,60,5,44,0x26c7ddff);
 OSScreenPutFontEx(s,3,3,input.text[0]?input.text:"Titre ou identifiant video");
 const char *labels[]={"Espace","Effacer",input.upper?"abc":"ABC",input.text[0]?"Chercher":"Accueil","Lire ID"};
 for(unsigned k=0;k<45;k++){
  int row=k/10,w=row==4?160:80,x=27+(k%10)*w;
  unsigned color=k==input.pos?0xb92b44ff:k>=43?0x006a83ff:0x203650ff;
  box(s,x,110+62*row,w-5,56,color);
  char letter[2]={0};
  if(k<40){letter[0]=keys[k];if(!input.upper&&k<26)letter[0]+=32;}
  const char *label=k<40?letter:labels[k-40];
  OSScreenPutFontEx(s,(x+w/2-8*strlen(label))/16,(126+62*row)/24,label);
 }
 OSScreenPutFontEx(s,2,18,notice);
 DCFlushRange(buffers[s],OSScreenGetBufferSizeEx(s));
 OSScreenFlipBuffersEx(s);
}
static void choose(int k){
 if(k<43){edit(&input,k);notice="X  Espace   Y  Maj.   -  Tout effacer";return;}
 if(!urlFor(input.text,k,url)){notice="ID invalide. Saisis les 11 caracteres.";return;}
 args=(SysAppBrowserArgs){.url=url,.urlSize=strlen(url)+1};
 int result=SYSSwitchToBrowser(&args);
 notice=result<0?"Ouverture du navigateur impossible.":"Ferme le navigateur pour revenir.";
}
static void moveCursor(unsigned b){
 int i=input.pos,row=i/10,col=i%10,n=row==4?5:10;
 if(b&VPAD_BUTTON_LEFT)col=(col+n-1)%n;
 if(b&VPAD_BUTTON_RIGHT)col=(col+1)%n;
 int next=(row+5+!!(b&VPAD_BUTTON_DOWN)-!!(b&VPAD_BUTTON_UP))%5;
 if(row!=next){if(row==4)col*=2;if(next==4)col/=2;}
 input.pos=next*10+col;
}
int main(void){
 WHBProcInit();
 OSScreenInit();
 for(int s=0;s<2;s++){
  buffers[s]=memalign(256,OSScreenGetBufferSizeEx(s));
  if(!buffers[s])goto done;
  OSScreenSetBufferEx(s,buffers[s]);OSScreenEnableEx(s,1);
 }
 updateStart();
 char lastStatus[96]="";
 bool touched=false,dirty=true;
 while(WHBProcIsRunning()){
  if(!ProcUIInForeground()){dirty=true;OSSleepTicks(OSMillisecondsToTicks(30));continue;}
  updateTick();
  if(strcmp(lastStatus,updateStatus())){snprintf(lastStatus,sizeof lastStatus,"%s",updateStatus());dirty=true;}
  if(dirty){draw(SCREEN_DRC);draw(SCREEN_TV);dirty=false;}
  VPADStatus pad; VPADReadError error;
  if(VPADRead(VPAD_CHAN_0,&pad,1,&error)>0&&error==VPAD_READ_SUCCESS){
   unsigned b=pad.trigger;
   VPADTouchData tp={0};
   VPADGetTPCalibratedPointEx(VPAD_CHAN_0,VPAD_TP_854X480,&tp,&pad.tpNormal);
   bool down=tp.touched&&tp.validity==VPAD_VALID;
   if(down&&!touched){
    int k=hit(tp.x,tp.y);
    if(k>=0){input.pos=k;choose(k);dirty=true;}
   }else if(b){
    moveCursor(b);
    if(b&VPAD_BUTTON_L)updatePress();
    else if(b&VPAD_BUTTON_R)updateCancel();
    else if(b&VPAD_BUTTON_PLUS)choose(43);
    else if(b&VPAD_BUTTON_A)choose(input.pos);
    else if(b&VPAD_BUTTON_B)choose(41);
    else if(b&VPAD_BUTTON_X)choose(40);
    else if(b&VPAD_BUTTON_Y)choose(42);
    else if(b&VPAD_BUTTON_MINUS)input.text[0]=0;
    dirty=true;
   }
   touched=down;
  }
  OSSleepTicks(OSMillisecondsToTicks(16));
 }
done:
 updateShutdown();
 for(int s=0;s<2;s++)if(buffers[s])OSScreenEnableEx(s,0);
 OSScreenShutdown();
 free(buffers[0]);free(buffers[1]);WHBProcShutdown();
 return 0;
}
