#include "ui.h"
#include <assert.h>
static void save(const char *name,bool pad){
 render(pad,"A jour   L Verifier");
 FILE *f=fopen(name,"wb");assert(f);
 for(int y=0;y<480;y++)for(int x=0;x<854;x++){
  unsigned c=frame[y][x];fputc(c>>24,f);fputc(c>>16,f);fputc(c>>8,f);
 }
 fclose(f);
}
int main(void){
 for(int i=0;i<3;i++){
  assert(homeHit(60,106+50*i)==i);
  assert(homeHit(277+224*i,160)==3+i);
  assert(homeHit(277+224*i,370)==6+i);
 }
 assert(quitAction(false,true,false,0,0));
 assert(quitAction(false,false,true,75,384));
 assert(!quitAction(true,true,false,0,0));
 assert(!quitAction(true,false,true,75,384));
 assert(!quitAction(false,false,true,141,384));
 assert(!quitAction(false,false,false,75,384));
 assert(homeHit(853,479)==-1);
 focus=0;moveHome(1,0);assert(focus==3);save("home.rgb",true);
 typing=true;save("keyboard.rgb",true);save("tv.rgb",false);
 for(int i=0;i<45;i++){
  int x=i<40?67+i%10*80:107+(i-40)*160;
  assert(hit(x,138+62*(i/10))==i);
 }
 for(int i=0;i<45;i++) for(int dx=-1;dx<=1;dx++) for(int dy=-1;dy<=1;dy++){
  input.pos=i;moveCursor(dx,dy);assert(input.pos<45);
 }
 for(int i=0;i<9;i++) for(int dx=-1;dx<=1;dx++) for(int dy=-1;dy<=1;dy++){
  focus=i;moveHome(dx,dy);assert(focus>=0&&focus<9);
 }
 unsigned seed=17;
 for(int i=0;i<100000;i++){
  seed=seed*1664525u+1013904223u;
  moveCursor((int)(seed%3)-1,(int)((seed>>5)%3)-1);
  assert(input.pos<45);
  edit(&input,input.pos);assert(strlen(input.text)<=LIMIT);
  if(i%100==0){typing=(i%300!=0);render(true,"v11.1   |   L  Verifier les mises a jour");}
 }
 return 0;
}
