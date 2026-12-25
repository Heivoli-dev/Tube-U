#include <coreinit/thread.h>
#include <coreinit/time.h>
#include <whb/proc.h>
#include <whb/log.h>
#include <whb/log_console.h>
int main(void){
 WHBProcInit();
 WHBLogConsoleInit();
 WHBLogPrintf("TUBE U  /  Test Aroma");
 WHBLogPrintf("Pour lire une video sur le Mac, lance Tube U.command");
 WHBLogPrintf("puis ouvre son adresse dans le navigateur Wii U.");
 WHBLogPrintf("HOME : quitter");
 while(WHBProcIsRunning()){
  WHBLogConsoleDraw();
  OSSleepTicks(OSMillisecondsToTicks(50));
 }
 WHBLogConsoleFree();
 WHBProcShutdown();
 return 0;
}
