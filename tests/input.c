#include <assert.h>
#include "tube.h"
int main(void){
 Input q={0};char url[256];
 for(int i=0;i<40;i++)assert(hit(67+i%10*80,141+i/10*62)==i);
 for(int i=0;i<5;i++)assert(hit(107+i*160,389)==40+i);
 assert(hit(0,0)==-1&&hit(827,419)==-1&&hit(100,420)==-1);
 edit(&q,41);edit(&q,0);edit(&q,40);edit(&q,42);edit(&q,1);
 assert(!strcmp(q.text,"a Z"));assert(urlFor(q.text,43,url));
 assert(!strcmp(url,"https://m.youtube.com/results?search_query=a%20Z"));
 for(int i=0;i<80;i++)edit(&q,0);
 assert(strlen(q.text)==LIMIT);
 assert(urlFor("M7lc1UVf-VE",44,url)&&!strcmp(url,"https://www.youtube.com/watch?v=M7lc1UVf-VE"));
 assert(!urlFor("M7lc1UVf/VE",44,url)&&!urlFor("",44,url));
 assert(urlFor("",43,url)&&!strcmp(url,"https://m.youtube.com/"));
}
