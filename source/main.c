#include <coreinit/cache.h>
#include <coreinit/screen.h>
#include <coreinit/thread.h>
#include <coreinit/time.h>
#include <malloc.h>
#include <proc_ui/procui.h>
#include <sysapp/switch.h>
#include <vpad/input.h>
#include <whb/proc.h>
#include <sndcore2/core.h>
#include "ui.h"
#include "update.h"

static void *buffers[2];

static char url[256];
static SysAppBrowserArgs args;
static void draw(int s){
 char banner[128];
 snprintf(banner,sizeof banner,"v%u.%u   |   %s",(unsigned)BUILD_NUM,(unsigned)BUILD_TRY,updateStatus());
 render(s==SCREEN_DRC,banner);
 int w=854,h=480;
 if(s==SCREEN_TV){
  unsigned bytes=OSScreenGetBufferSizeEx(s);
  if(bytes>=1920u*1080*8){w=1920;h=1080;}
  else if(bytes>=1280u*720*8){w=1280;h=720;}
 }
 for(int y=0;y<h;y++){
  const uint32_t *line=frame[y*480/h];
  for(int x=0;x<w;x++)OSScreenPutPixelEx(s,x,y,line[x*854/w]);
 }
 DCFlushRange(buffers[s],OSScreenGetBufferSizeEx(s));
 OSScreenFlipBuffersEx(s);
}
static void openPage(const char *query,int action){
 if(!urlFor(query,action,url)){notice="ID invalide. Saisis les 11 caracteres.";return;}
 args=(SysAppBrowserArgs){.url=url,.urlSize=strlen(url)+1};
 int result=SYSSwitchToBrowser(&args);
 notice=result<0?"Ouverture du navigateur impossible.":"";
}
static void choose(int k){
 notice="";
 if(!typing){
  focus=k;
  if(k==0)typing=true;
  else if(k==1)openPage("",43);
  else if(k==2)focus=6;
  else if(k<6)openPage(ids[k-3],44);
  else openPage(topics[k-6],43);
 }else if(k<43){input.pos=k;edit(&input,k);}
 else openPage(input.text,k);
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
 bool ownAudio=!AXIsInit();
 if(ownAudio)AXInit();
 OSScreenInit();
 for(int s=0;s<2;s++){
  buffers[s]=memalign(256,OSScreenGetBufferSizeEx(s));
  if(!buffers[s])goto done;
  OSScreenSetBufferEx(s,buffers[s]);OSScreenEnableEx(s,1);
 }
 draw(SCREEN_DRC);draw(SCREEN_TV);
 updateStart();
 char lastStatus[96]="";
 bool touched=false,dirty=true;
 unsigned held=0;
 while(WHBProcIsRunning()){
  if(!ProcUIInForeground()){dirty=true;OSSleepTicks(OSMillisecondsToTicks(30));continue;}
  updateTick();
  if(strcmp(lastStatus,updateStatus())){snprintf(lastStatus,sizeof lastStatus,"%s",updateStatus());dirty=true;}
  if(dirty){draw(SCREEN_DRC);draw(SCREEN_TV);dirty=false;}
  VPADStatus pad; VPADReadError error;
  if(VPADRead(VPAD_CHAN_0,&pad,1,&error)>0&&error==VPAD_READ_SUCCESS){
   unsigned b=pad.trigger|((pad.hold&~held)&(VPAD_BUTTON_L|VPAD_BUTTON_R));
   held=pad.hold;
   VPADTouchData tp={0};
   VPADGetTPCalibratedPointEx(VPAD_CHAN_0,VPAD_TP_854X480,&tp,&pad.tpNormal);
   bool down=tp.touched&&tp.validity==VPAD_VALID;
   if((b&VPAD_BUTTON_L)||(down&&!touched&&tp.y<60&&tp.x>=225)){
    notice="";
    updatePress();
    draw(SCREEN_DRC);draw(SCREEN_TV);
    dirty=true;
   }else if(down&&!touched){
    int k=typing?hit(tp.x,tp.y):homeHit(tp.x,tp.y);
    if(k>=0){choose(k);dirty=true;}
   }else if(b){
    notice="";
    if(typing)moveCursor(b);
    else moveHome(!!(b&VPAD_BUTTON_RIGHT)-!!(b&VPAD_BUTTON_LEFT),!!(b&VPAD_BUTTON_DOWN)-!!(b&VPAD_BUTTON_UP));
    if(b&VPAD_BUTTON_R)updateCancel();
    else if(b&VPAD_BUTTON_B){typing=false;focus=0;}
    else if(!typing){
     if(b&VPAD_BUTTON_A)choose(focus);
     else if(b&(VPAD_BUTTON_X|VPAD_BUTTON_PLUS))choose(0);
    }
    else if(b&VPAD_BUTTON_PLUS)choose(43);
    else if(b&VPAD_BUTTON_A)choose(input.pos);
    else if(b&VPAD_BUTTON_ZL)choose(41);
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
 if(ownAudio&&AXIsInit())AXQuit();
 for(int s=0;s<2;s++)if(buffers[s])OSScreenEnableEx(s,0);
 OSScreenShutdown();
 free(buffers[0]);free(buffers[1]);WHBProcShutdown();
 return 0;
}
