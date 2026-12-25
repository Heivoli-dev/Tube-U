#include <coreinit/cache.h>
#include <coreinit/screen.h>
#include <coreinit/thread.h>
#include <coreinit/time.h>
#include <malloc.h>
#include <proc_ui/procui.h>
#include <sysapp/switch.h>
#include <sysapp/launch.h>
#include <coreinit/systeminfo.h>
#include <stdatomic.h>
#include <vpad/input.h>
#include <whb/proc.h>
#include <sndcore2/core.h>
#include "ui.h"
#include "update.h"

static void *buffers[2];
static atomic_uint exitRequested;
static uint32_t homeDenied(void *context){
 (void)context;
 atomic_store(&exitRequested,true);
 return 0;
}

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
 updateCancel();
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
int main(void){
 // WHB may disable HOME for legacy launchers and register its own callback.
 OSEnableHomeButtonMenu(TRUE);
 WHBProcInit();
 if(OSIsHomeButtonMenuEnabled())
  ProcUIRegisterCallback(PROCUI_CALLBACK_HOME_BUTTON_DENIED,homeDenied,NULL,100);
 bool exiting=false;
 bool ownAudio=!AXIsInit();
 if(ownAudio)AXInit();
 OSScreenInit();
 for(int s=0;s<2;s++){
  buffers[s]=memalign(256,OSScreenGetBufferSizeEx(s));
  if(!buffers[s])goto done;
  OSScreenSetBufferEx(s,buffers[s]);OSScreenEnableEx(s,1);
 }

 char lastStatus[96]="";
 bool touched=false,dirty=true,refreshTV=true,wasTyping=false;
 unsigned held=0;
 while(WHBProcIsRunning()){
  if(exiting){OSSleepTicks(OSMillisecondsToTicks(16));continue;}
  if(!ProcUIInForeground()){dirty=refreshTV=true;OSSleepTicks(OSMillisecondsToTicks(30));continue;}
  if(atomic_load(&exitRequested)){
   updateCancel();
   exiting=true;
   SYSLaunchMenu();
   continue;
  }
  updateTick();
  if(strcmp(lastStatus,updateStatus())){snprintf(lastStatus,sizeof lastStatus,"%s",updateStatus());dirty=refreshTV=true;}
  if(dirty){
   draw(SCREEN_DRC);
   if(refreshTV||!typing||!wasTyping)draw(SCREEN_TV);
   wasTyping=typing;
   dirty=refreshTV=false;
  }
  VPADStatus pad; VPADReadError error;
  if(VPADRead(VPAD_CHAN_0,&pad,1,&error)>0&&error==VPAD_READ_SUCCESS){
   unsigned b=pad.trigger|((pad.hold&~held)&(VPAD_BUTTON_L|VPAD_BUTTON_R));
   held=pad.hold;
   VPADTouchData tp={0};
   VPADGetTPCalibratedPointEx(VPAD_CHAN_0,VPAD_TP_854X480,&tp,&pad.tpNormal);
   bool down=tp.touched&&tp.validity==VPAD_VALID;
   if(quitAction(typing,b&VPAD_BUTTON_MINUS,down&&!touched,tp.x,tp.y)||
      ((b&VPAD_BUTTON_HOME)&&!OSIsHomeButtonMenuEnabled())){
    atomic_store(&exitRequested,true);
    continue;
   }
   if((b&VPAD_BUTTON_L)||(down&&!touched&&tp.y<60&&tp.x>=225)){
    notice="";
    updatePress();
    dirty=refreshTV=true;
   }else if(down&&!touched){
    int k=typing?hit(tp.x,tp.y):homeHit(tp.x,tp.y);
    if(k>=0){choose(k);dirty=true;}
   }else if(b){
    notice="";
    int dx=!!(b&VPAD_BUTTON_RIGHT)-!!(b&VPAD_BUTTON_LEFT);
    int dy=!!(b&VPAD_BUTTON_DOWN)-!!(b&VPAD_BUTTON_UP);
    if(typing)moveCursor(dx,dy);
    else moveHome(dx,dy);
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
