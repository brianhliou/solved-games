/* Independent cross-check: separate representation, separate move generator,
   value iteration to fixpoint instead of a retrograde queue.
   Build for the 3x3 test board only: gcc -O2 -DBW=3 -DBH=3 -o xref xref.c
   Same output format as `ttc --dump`, so the two can be diffed. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#define NS (BW*BH)
/* cell: 4-bit code, deliberately a different mapping from core.h */
/* 0 empty; white: 1 N, 2 B, 3 R, 4 pawn-up, 5 pawn-down
   black: 6 N, 7 B, 8 R, 9 pawn-down(toward rank 0), 10 pawn-up */
typedef struct { int8_t c[NS]; int8_t side; } Pos;
static int colr(int v){ return v==0?-1 : v<=5?0:1; }
static int typr(int v){ if(!v) return -1; if(v<=3) return v-1; if(v==4||v==10) return 3; if(v==5||v==9) return 3; return v-6+0; }
static int dirr(int v){ if(v==4||v==10) return 0; if(v==5||v==9) return 1; return 0; } /* 0 up 1 down */
static int legal(int v,int s){ if(!v) return 1; if(typr(v)!=3) return 1; int y=s/BW;
  return dirr(v)==0 ? y<BH-1 : y>0; }
static int turnr(int d,int s){ int y=s/BW; if(y==BH-1) return 1; if(y==0) return 0; return d; }
static int mkv(int col,int typ,int dir){ /* dir 0=up,1=down; ignored unless pawn */
  if(typ<3) return col? 6+typ : 1+typ;
  return col? (dir?9:10) : (dir?5:4); }
static int legalv(int col,int typ,int dir,int s){ return legal(mkv(col,typ,dir),s); }
static int typr_fix(int v){ if(!v) return -1; if(v<=3) return v-1; if(v>=6&&v<=8) return v-6; return 3; }
static uint64_t key(const Pos*p){ uint64_t k=(uint64_t)p->side; for(int i=0;i<NS;i++) k=(k<<4)|(uint8_t)p->c[i]; return k; }
static void mirror(const Pos*a,Pos*b){ for(int i=0;i<NS;i++) b->c[i]=a->c[i];
  for(int s=0;s<NS;s++){ int ms=(BH-1-s/BW)*BW+(BW-1-s%BW), v=a->c[s];
    b->c[ms]= v&&typr(v)==3 ? mkv(1-colr(v),3,1-dirr(v)) : (v?mkv(1-colr(v),typr(v),0):0); }
  b->side=1-a->side; }

/* ---------- hash map ---------- */
static uint64_t *hk; static uint32_t *hv; static size_t hcap, hn;
static void hinit(size_t cap){ hcap=cap; hk=calloc(cap,8); hv=calloc(cap,4); hn=0; }
static size_t hslot(uint64_t k){ size_t i=(size_t)((k*1146111111111111111ull)>>20)%hcap; while(hk[i]&&hk[i]!=k+1) i=(i+1)%hcap; return i; }
static int32_t hfind(uint64_t k){ size_t i=hslot(k); return hk[i]? (int32_t)hv[i] : -1; }
static void hput(uint64_t k,uint32_t v){ size_t i=hslot(k); if(!hk[i]){ hk[i]=k+1; hn++; } hv[i]=v; }

static int nmoves(const Pos*p,int8_t*out,int cap);
/* brute force successor generation */
static int succ(const Pos*p,Pos*out,int cap){
  int n=0, side=p->side;
  int on[2][4]; memset(on,0,sizeof on);
  for(int s=0;s<NS;s++) if(p->c[s]) on[colr(p->c[s])][typr_fix(p->c[s])]=1;
  for(int s=0;s<NS;s++) if(!p->c[s])
    for(int t=0;t<4;t++) if(!on[side][t]){
      if(t==3){ for(int d=0;d<2;d++){ if(!legalv(side,3,d,s)) continue; Pos q=*p; q.c[s]=mkv(side,3,turnr(side==0?0:1,s)); q.side=1-side; out[n++]=q; } }
      else { Pos q=*p; q.c[s]=mkv(side,t,0); q.side=1-side; out[n++]=q; } }
  for(int s=0;s<NS;s++){
    int v=p->c[s]; if(!v||colr(v)!=side) continue;
    int x=s%BW,y=s/BW,t=typr_fix(v);
    if(t==0){ int ox[8]={1,2,2,1,-1,-2,-2,-1},oy[8]={2,1,-1,-2,-2,-1,1,2};
      for(int i=0;i<8;i++){ int nx=x+ox[i],ny=y+oy[i]; if(nx<0||nx>=BW||ny<0||ny>=BH) continue;
        int w=p->c[ny*BW+nx]; if(w&&colr(w)==side) continue; Pos q=*p; q.c[ny*BW+nx]=v; q.c[s]=0; q.side=1-side; out[n++]=q; } }
    else if(t==1||t==2){
      for(int k=0;k<4;k++){
        int dx = t==1 ? (k<2?1:-1) : (k==0?1:k==2?-1:0);
        int dy = t==1 ? ((k==0||k==2)?1:-1) : (k==1?1:k==3?-1:0);
        for(int nx=x+dx,ny=y+dy; nx>=0&&nx<BW&&ny>=0&&ny<BH; nx+=dx,ny+=dy){
          int w=p->c[ny*BW+nx];
          if(!w){ Pos q=*p; q.c[ny*BW+nx]=v; q.c[s]=0; q.side=1-side; out[n++]=q; }
          else { if(colr(w)!=side){ Pos q=*p; q.c[ny*BW+nx]=v; q.c[s]=0; q.side=1-side; out[n++]=q; } break; } } } }
    else { int dy=dirr(v)==0?1:-1, ny=y+dy;
      if(ny>=0&&ny<BH){ int w=p->c[ny*BW+x];
        if(!w){ Pos q=*p; int nv=v; if(ny==BH-1) nv=mkv(side,3,1); if(ny==0) nv=mkv(side,3,0);
          q.c[ny*BW+x]=nv; q.c[s]=0; q.side=1-side; out[n++]; out[n-1]=q; }
        for(int k=-1;k<=1;k+=2){ int nx=x+k; if(nx<0||nx>=BW) continue; int w2=p->c[ny*BW+nx];
          if(w2&&colr(w2)!=side){ Pos q=*p; int nv=v; if(ny==BH-1) nv=mkv(side,3,1); if(ny==0) nv=mkv(side,3,0);
            q.c[ny*BW+nx]=nv; q.c[s]=0; q.side=1-side; out[n++]=q; } } } }
  }
  return n;
}
static int winline(const Pos*p){
  int col=-1;
  for(int y=0;y<BH;y++){ col=p->c[y*BW]?colr(p->c[y*BW]):-1;
    for(int x=1;col>=0&&x<BW;x++) if(!p->c[y*BW+x]||colr(p->c[y*BW+x])!=col) col=-1; if(col>=0) return col; }
  for(int x=0;x<BW;x++){ col=p->c[x]?colr(p->c[x]):-1;
    for(int y=1;col>=0&&y<BH;y++) if(!p->c[y*BW+x]||colr(p->c[y*BW+x])!=col) col=-1; if(col>=0) return col; }
  if(BW==BH){ col=p->c[0]?colr(p->c[0]):-1;
    for(int i=1;col>=0&&i<BW;i++) if(!p->c[i*BW+i]||colr(p->c[i*BW+i])!=col) col=-1; if(col>=0) return col;
    col=p->c[BW-1]?colr(p->c[BW-1]):-1;
    for(int i=1;col>=0&&i<BW;i++) if(!p->c[i*BW+(BW-1-i)]||colr(p->c[i*BW+(BW-1-i)])!=col) col=-1; if(col>=0) return col; }
  return -1;
}

static void mk(const int8_t*c,int side,char*out){ /* print in core.h codes */
  char*p=out; p+=sprintf(p,"B");
  for(int i=0;i<NS;i++){ int v=c[i], code=0;
    if(v) code = 1 + (colr(v))*5 + (typr_fix(v)<3?typr_fix(v):3+dirr(v));
    p+=sprintf(p,"%2d,",code); }
  sprintf(p," %d",side);
}
static void print_succ_of(const char*str,int side){
  int cur[NS]; const char*p=str;
  for(int i=0;i<NS;i++){ cur[i]=strtol(p,(char**)&p,10); if(*p==',') p++; }
  Pos q; for(int i=0;i<NS;i++) q.c[i]=(int8_t)cur[i]; q.side=side;
  Pos out[512]; int n=succ(&q,out,512); char buf[8*NS+8];
  for(int i=0;i<n;i++){ mk(out[i].c,out[i].side,buf); printf("%s\n",buf); }
}

/* file-scope so clang (and Apple's compiler, which has no nested functions) accepts it */
static int ubit(int v){ int c=v<=5?0:1, t=(v<=3?v-1:(v==4||v==5?3:(v<=8?v-6:3))); return c*4+t; }
static int xcur[NS]; static Pos *xall; static uint32_t xnall;
static void rec(int k,int used){
  if(k==NS){ Pos p; for(int i=0;i<NS;i++) p.c[i]=(int8_t)xcur[i]; p.side=0; xall[xnall++]=p; return; }
  xcur[k]=0; rec(k+1,used);
  for(int v=1;v<=10;v++){ int bit=ubit(v); if((used>>bit)&1) continue; if(!legal(v,k)) continue;
    xcur[k]=v; rec(k+1,used|(1<<bit)); }
  xcur[k]=0;
}
static int cmpu64(const void*a,const void*b){ uint64_t x=*(const uint64_t*)a,y=*(const uint64_t*)b; return x<y?-1:x>y; }
int main(int argc,char**argv){
  if(argc>=4&&!strcmp(argv[1],"--moves")){ print_succ_of(argv[2],atoi(argv[3])); return 0; }
  (void)argc;(void)argv;
  /* enumerate every legal board by DFS over squares (each piece used once) */
  Pos *all=malloc(sizeof(Pos)*9000000u); uint32_t nall=0; xall=all; xnall=0;
  hinit(1u<<25);
  int *cur=xcur;
  rec(0,0); nall=xnall; fprintf(stderr,"boards=%u\n",nall);
  /* build the state list: every board x 2 sides, dedup by key */
  hinit(1u<<25);
  uint32_t n=0; Pos *st=malloc((size_t)sizeof(Pos)*nall*2);
  for(uint32_t i=0;i<nall;i++) for(int s=0;s<2;s++){ Pos q=all[i]; q.side=s; uint64_t k=key(&q);
    if(hfind(k)>=0) continue; hput(k,n); st[n++]=q; }
  free(all);
  fprintf(stderr,"xref: boards=%u states=%u\n",nall,n);
  uint8_t *v=calloc(n,1); uint8_t *dv=malloc(n); memset(dv,255,n); /* 0 unk 1 win 2 loss */
  Pos *ch=malloc(sizeof(Pos)*200); int *cid=malloc(sizeof(int)*200);
  for(uint32_t i=0;i<n;i++) if(winline(&st[i])>=0){ v[i]=2; dv[i]=0; }
  int changed=1,pass=0;
  while(changed){ changed=0; pass++;
    for(uint32_t i=0;i<n;i++){ if(v[i]) continue;
      int m=succ(&st[i],ch,200); if(!m){ continue; }
      int anyloss=0,allwin=1;
      for(int j=0;j<m;j++){ uint64_t k=key(&ch[j]); int32_t id=hfind(k); if(id<0){ fprintf(stderr,"MISSING from:"); for(int q=0;q<NS;q++) fprintf(stderr,"%d,",st[i].c[q]); fprintf(stderr," side=%d ->",st[i].side); for(int q=0;q<NS;q++) fprintf(stderr,"%d,",ch[j].c[q]); fprintf(stderr," side=%d\n",ch[j].side); return 1; }
        if(v[id]==2) anyloss=1; if(v[id]!=1) allwin=0; }
      if(anyloss){ v[i]=1; changed=1; } else if(allwin){ v[i]=2; changed=1; } } }
  /* distances by level */
  changed=1;
  while(changed){ changed=0;
    for(uint32_t i=0;i<n;i++){
      if(v[i]==1){ int best=255; int m=succ(&st[i],ch,200);
        for(int j=0;j<m;j++){ int32_t id=hfind(key(&ch[j])); if(v[id]==2&&dv[id]!=255&&dv[id]<best) best=dv[id]; }
        if(best!=255&&dv[i]!=best+1){ dv[i]=best+1; changed=1; } }
      else if(v[i]==2&&dv[i]!=0){ int m=succ(&st[i],ch,200); if(!m){ dv[i]=0; continue; }
        int worst=-1,allknown=1;
        for(int j=0;j<m;j++){ int32_t id=hfind(key(&ch[j])); if(v[id]!=1||dv[id]==255){ allknown=0; break; } if(dv[id]>worst) worst=dv[id]; }
        if(allknown){ if(dv[i]!=(uint8_t)(worst+1)){ dv[i]=worst+1; changed=1; } } } } }
  /* print the mirror-folded representatives */
  long cw=0,cl=0,cd=0; int md=0;
  uint64_t *keys=malloc(sizeof(uint64_t)*n); for(uint32_t i=0;i<n;i++) keys[i]=key(&st[i]);
  /* sort keys to print deterministically */
  qsort(keys,n,8,cmpu64);
  for(uint32_t i=0;i<n;i++){ int32_t id=hfind(keys[i]); Pos q=st[id], m2; mirror(&q,&m2);
    if(key(&m2)<keys[i]) continue;
    { char a[8*NS+8],b2[8*NS+8]; mk(q.c,q.side,a); mk(m2.c,m2.side,b2);
      if(strcmp(a,b2)<=0) printf("%s %d %d\n",a,v[id],dv[id]==255?0:dv[id]); else printf("%s %d %d\n",b2,v[id],dv[id]==255?0:dv[id]); }
    if(v[id]==1) cw++; else if(v[id]==2) cl++; else cd++; if(dv[id]!=255&&dv[id]>md) md=dv[id]; }
  fprintf(stderr,"xref totals W=%ld L=%ld D=%ld maxdist=%d\n",cw,cl,cd,md);
  return 0;
}
