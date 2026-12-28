/* Written by the maintainer, not by Alious: runs ttc.c, then counts its stored opening values by ply. */
#define main ttc_main
#include "ttc.c"
#undef main
int main(int argc,char**argv){
  int rc=ttc_main(argc,argv); if(rc||!om) return rc;
  u64 n[8][3]; memset(n,0,sizeof n); int c[NS];
  for(size_t i=0;i<=omask;i++) if(om[i].k){ unrank_board(om[i].k-1,c); int p=0; for(int s=0;s<NS;s++) p+=c[s]!=0; n[p][om[i].v>>8]++; }
  for(int p=0;p<6;p++) printf("tally ply %d W=%llu D=%llu L=%llu\n",p,(unsigned long long)n[p][2],(unsigned long long)n[p][1],(unsigned long long)n[p][0]);
  return 0;
}
