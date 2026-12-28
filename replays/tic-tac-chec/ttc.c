/* ttc core: cells, rank/unrank, mirror. shared by solver and tests. */
#ifndef TTC_CORE_H
#define TTC_CORE_H
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#ifndef BW
#define BW 4
#endif
#ifndef BH
#define BH 4
#endif
#define NS (BW*BH)
typedef uint64_t u64; typedef uint32_t u32; typedef uint8_t u8;

/* cell codes: 0 empty; 1..5 white N B R P(up) P(down); 6..10 black likewise.
   up = moves toward rank BH-1, down = toward rank 0.  Pawn direction legality
   depends only on the square: a pawn on its far rank has already turned. */
static inline int mkcell(int col,int typ,int dir){ return 1+col*5+(typ<3?typ:3+dir); }
static inline int ccol(int c){ return (c-1)/5; }
static inline int ctyp(int c){ int t=(c-1)%5; return t<3?t:3; }
static inline int cdir(int c){ int t=(c-1)%5; return t<3?0:t-3; }
static inline int ry(int s){ return s/BW; }
static inline int rx(int s){ return s%BW; }
static inline int ndirs(int s){ int r=ry(s); return (r<BH-1)+(r>0); }
static inline int turn(int dir,int s){ int r=ry(s); if(r==BH-1) return 1; if(r==0) return 0; return dir; }
static inline int celllegal(int c,int s){ if(!c) return 1; if(ctyp(c)!=3) return 1; return cdir(c)==0 ? ry(s)<BH-1 : ry(s)>0; }
static inline int availbit(int c){ int col=ccol(c), t=(c-1)%5, b=col?4:0; return t<3 ? (1<<(b+t)) : (1<<(b+3)); }

static u64 Ctab[NS+1][256];
static void build_ctab(void){
  for(int a=0;a<256;a++) Ctab[NS][a]=1;
  for(int k=NS-1;k>=0;k--) for(int a=0;a<256;a++){
    u64 v=Ctab[k+1][a];
    for(int b=0;b<3;b++) if(a&(1<<b)) v+=Ctab[k+1][a&~(1<<b)];
    if(a&8) v+=(u64)ndirs(k)*Ctab[k+1][a&~8];
    for(int b=0;b<3;b++) if(a&(1<<(4+b))) v+=Ctab[k+1][a&~(1<<(4+b))];
    if(a&128) v+=(u64)ndirs(k)*Ctab[k+1][a&~128];
    Ctab[k][a]=v;
  }
}
static u64 rank_board(const int*cells){
  int a=255; u64 r=0;
  for(int k=0;k<NS;k++){
    int c=cells[k];
    for(int e=0;e<c;e++){
      if(!celllegal(e,k)) continue;
      if(!e) r+=Ctab[k+1][a];
      else { int b=availbit(e); if(a&b) r+=Ctab[k+1][a&~b]; }
    }
    if(c) a&=~availbit(c);
  }
  return r;
}
static void unrank_board(u64 r,int*cells){
  int a=255;
  for(int k=0;k<NS;k++){
    int ch=-1;
    for(int e=0;e<11;e++){
      if(!celllegal(e,k)) continue;
      u64 cnt;
      if(!e) cnt=Ctab[k+1][a];
      else { int b=availbit(e); if(!(a&b)) continue; cnt=Ctab[k+1][a&~b]; }
      if(r<cnt){ ch=e; break; } r-=cnt;
    }
    cells[k]=ch; if(ch) a&=~availbit(ch);
  }
}
/* colour swap + 180-degree rotation; pawn directions flip, side to move flips */
static void mirror_cells(const int*src,int*dst){
  for(int s=0;s<NS;s++){
    int ms=(BH-1-ry(s))*BW+(BW-1-rx(s)), c=src[s];
    if(!c){ dst[ms]=0; continue; }
    int t=ctyp(c);
    dst[ms]=mkcell(1-ccol(c),t,t==3?1-cdir(c):0);
  }
}
/* colour owning a complete row, file or long diagonal, else -1 */
static int winner(const int*cells){
  int col=-1;
  for(int y=0;y<BH;y++){ col=cells[y*BW]?ccol(cells[y*BW]):-1;
    for(int x=1;col>=0&&x<BW;x++) if(!cells[y*BW+x]||ccol(cells[y*BW+x])!=col) col=-1;
    if(col>=0) return col; }
  for(int x=0;x<BW;x++){ col=cells[x]?ccol(cells[x]):-1;
    for(int y=1;col>=0&&y<BH;y++) if(!cells[y*BW+x]||ccol(cells[y*BW+x])!=col) col=-1;
    if(col>=0) return col; }
  if(BW==BH){ col=cells[0]?ccol(cells[0]):-1;
    for(int i=1;col>=0&&i<BW;i++) if(!cells[i*BW+i]||ccol(cells[i*BW+i])!=col) col=-1;
    if(col>=0) return col;
    col=cells[BW-1]?ccol(cells[BW-1]):-1;
    for(int i=1;col>=0&&i<BW;i++) if(!cells[i*BW+(BW-1-i)]||ccol(cells[i*BW+(BW-1-i)])!=col) col=-1;
    if(col>=0) return col; }
  return -1;
}
static inline int handmask(const int*cells,int col){
  int m=0x0F; for(int s=0;s<NS;s++){ int c=cells[s]; if(c&&ccol(c)==col) m&=~(1<<ctyp(c)); } return m;
}
static inline int pc(int v){ return __builtin_popcount(v); }
#endif
/* Tic Tac Chec (4x4, Dream Green 1998 rules) - dense retrograde solver.
 * gcc -O2 -o ttc solve.c                4x4  (~20 GB RAM)
 * gcc -O2 -DBW=3 -DBH=3 -o ttc3 solve.c 3x3 test board (~small)
 */
#include <stdlib.h>

#define UNK 0
#define WIN 1
#define LOSS 2

static void fmt_cells(const int*c,char*buf);
static u64 B;
int cur_child[NS]; int cur_child_side;                 /* number of legal boards */
static u8 *val, *rem, *dist;  /* indexed by 2*r+side, r = min(rank,rank(mirror)) */
static u32 *qrank; static u8 *qside; static size_t qhead, qtail, qcap;

static void qpush(u32 r,u8 s){
  if(qtail==qcap){ qcap=qcap?qcap*2:1<<20;
    qrank=realloc(qrank,qcap*sizeof(u32)); qside=realloc(qside,qcap);
    if(!qrank||!qside){ fprintf(stderr,"queue realloc failed\n"); exit(1);} }
  qrank[qtail]=r; qside[qtail]=s; qtail++;
}
/* canonical slot of a position: fold the mirror, flipping the side when folded */
/* Canonical slot.  The group is colour-swap composed with a 180 rotation; it acts
   on (board, side to move) and has no fixed state, but it does have fixed BOARDS
   (a board can be its own mirror when the pieces swap into each other's squares,
   e.g. a white knight and a black knight on 180-symmetric squares).  A fixed
   board's two sides are the same orbit, so they share one slot. */
static u64 slot_of(const int*cells,int side,u32*rout){
  int m[NS]; u64 r=rank_board(cells), rm; mirror_cells(cells,m); rm=rank_board(m);
  if(r==rm){ if(rout)*rout=(u32)r; return 2*r; }
  if(r<rm){ if(rout)*rout=(u32)r; return 2*r+side; }
  if(rout)*rout=(u32)rm; return 2*rm+(1-side);
}


/* ---------- forward move generator (clear version; used for audit and probes) ---------- */
static int gen(const int*cells,int side,int out[][NS]){
  int n=0;
  for(int s=0;s<NS;s++){
    int c=cells[s]; if(!c||ccol(c)!=side) continue;
    int x=rx(s), y=ry(s), t=ctyp(c);
    if(t==0){ static const int ox[8]={1,2,2,1,-1,-2,-2,-1}, oy[8]={2,1,-1,-2,-2,-1,1,2};
      for(int i=0;i<8;i++){ int nx=x+ox[i], ny=y+oy[i]; if(nx<0||nx>=BW||ny<0||ny>=BH) continue;
        int d=cells[ny*BW+nx]; if(d&&ccol(d)==side) continue;
        memcpy(out[n],cells,sizeof(int)*NS); out[n][s]=0; out[n][ny*BW+nx]=c; n++; } }
    else if(t==1||t==2){
      static const int bx[4]={1,1,-1,-1}, by[4]={1,-1,1,-1}, rxk[4]={1,0,-1,0}, ryk[4]={0,1,0,-1};
      for(int k=0;k<4;k++){ int dx=t==1?bx[k]:rxk[k], dy=t==1?by[k]:ryk[k];
        for(int nx=x+dx,ny=y+dy; nx>=0&&nx<BW&&ny>=0&&ny<BH; nx+=dx,ny+=dy){
          int d=cells[ny*BW+nx];
          if(!d||ccol(d)!=side){ memcpy(out[n],cells,sizeof(int)*NS); out[n][s]=0; out[n][ny*BW+nx]=c; n++; }
          if(d) break; } } }
    else { int dy=cdir(c)==0?1:-1, ny=y+dy;
      if(ny>=0&&ny<BH&&!cells[ny*BW+x]){ memcpy(out[n],cells,sizeof(int)*NS); out[n][s]=0;
        out[n][ny*BW+x]=mkcell(side,3,turn(cdir(c),ny*BW+x)); n++; }
      for(int k=-1;k<=1;k+=2){ int nx=x+k; if(nx<0||nx>=BW||ny<0||ny>=BH) continue;
        int d=cells[ny*BW+nx]; if(d&&ccol(d)!=side){ memcpy(out[n],cells,sizeof(int)*NS); out[n][s]=0;
          out[n][ny*BW+nx]=mkcell(side,3,turn(cdir(c),ny*BW+x)); n++; } } }
  }
  /* placements from hand */
  int hm=handmask(cells,side);
  for(int s=0;s<NS;s++) if(!cells[s])
    for(int t=0;t<4;t++) if(hm&(1<<t)){
      memcpy(out[n],cells,sizeof(int)*NS);
      out[n][s]=mkcell(side,t,t==3?turn(side==0?0:1,s):0); n++; }
  return n;
}

/* ---------- move counting (no copies) ---------- */
static int count_moves(const int*cells,int side){
  int n=0, empt=0;
  for(int s=0;s<NS;s++) if(!cells[s]) empt++;
  n+=pc(handmask(cells,side))*empt;
  for(int s=0;s<NS;s++){
    int c=cells[s]; if(!c||ccol(c)!=side) continue;
    int x=rx(s), y=ry(s), t=ctyp(c);
    if(t==0){ static const int ox[8]={1,2,2,1,-1,-2,-2,-1}, oy[8]={2,1,-1,-2,-2,-1,1,2};
      for(int i=0;i<8;i++){ int nx=x+ox[i], ny=y+oy[i]; if(nx<0||nx>=BW||ny<0||ny>=BH) continue;
        int d=cells[ny*BW+nx]; if(!d||ccol(d)!=side) n++; } }
    else if(t==1||t==2){
      static const int bx[4]={1,1,-1,-1}, by[4]={1,-1,1,-1}, rxk[4]={1,0,-1,0}, ryk[4]={0,1,0,-1};
      for(int k=0;k<4;k++){ int dx=t==1?bx[k]:rxk[k], dy=t==1?by[k]:ryk[k];
        for(int nx=x+dx,ny=y+dy; nx>=0&&nx<BW&&ny>=0&&ny<BH; nx+=dx,ny+=dy){
          int d=cells[ny*BW+nx];
          if(!d) n++;
          else { if(ccol(d)!=side) n++; break; }
        } } }
    else { int dy=cdir(c)==0?1:-1;
      int ny=y+dy; if(ny>=0&&ny<BH&&!cells[ny*BW+x]) n++;
      for(int k=-1;k<=1;k+=2){ int nx=x+k; if(nx<0||nx>=BW||ny<0||ny>=BH) continue;
        int d=cells[ny*BW+nx]; if(d&&ccol(d)!=side) n++; } }
  }
  return n;
}

static int checkmode=0; static u64 nbadpred=0;
/* ---------- visit a predecessor ---------- */
static void visit(const int*cells,int side,int vs,u8 ds){
  if(checkmode){
    static int out[512][NS]; int n=gen(cells,side,out);
    /* is (child) reachable from (cells,side)?  child = the state being retrograded */

    extern int cur_child[NS]; extern int cur_child_side; int ok=0;
    for(int i=0;i<n;i++){ if(out[i][0]!=cur_child[0]) continue; int same=1;
      for(int j=1;j<NS;j++) if(out[i][j]!=cur_child[j]){ same=0; break; }
      if(same){ ok=1; break; } }
    if(!ok){ nbadpred++; if(nbadpred<4){ printf("BAD PRED board:"); for(int j=0;j<NS;j++) printf("%2d,",cells[j]);
      printf(" side=%d (child side %d)\n",side,cur_child_side); } }
    return;
  }
  u32 r; u64 id=slot_of(cells,side,&r);
  if(val[id]!=UNK) return;
  if(vs==LOSS){ val[id]=WIN; dist[id]=ds+1; qpush(r,(u8)(id&1)); }
  else { if(rem[id]==0) return; if(--rem[id]==0){ val[id]=LOSS; dist[id]=ds+1; qpush(r,(u8)(id&1)); } }
}

/* generate every position from which `side` (the opponent) reaches (cells,side) */
static void preds(int*cells,int side,int vs,u8 ds){
  int Y=1-side;
  for(int d=0;d<NS;d++){
    int cd=cells[d]; if(!cd||ccol(cd)!=Y) continue;
    int ty=ctyp(cd), dy=cdir(cd);
    /* 1. Y placed this piece from hand on d */
    if(ty!=3 || dy==turn(Y==0?0:1,d)){
      cells[d]=0; visit(cells,Y,vs,ds); cells[d]=cd;
    }
    for(int o=0;o<NS;o++){
      if(cells[o]) continue;
      int ox=rx(o), oy=ry(o), dx=rx(d), dy2=ry(d);
      if(ty<3){
        cells[o]=cd; cells[d]=0;
        int ok=0;
        if(ty==0){ int ax=abs(ox-dx), ay=abs(oy-dy2); ok=(ax==1&&ay==2)||(ax==2&&ay==1); }
        else {
          int stx=0, sty=0;
          if(ty==2){ if(dx==ox) sty=dy2>oy?1:-1; else if(dy2==oy) stx=dx>ox?1:-1; }
          else { if(abs(dx-ox)==abs(dy2-oy)){ stx=dx>ox?1:-1; sty=dy2>oy?1:-1; } }
          ok=(stx||sty);
          if(ok){ for(int nx=ox+stx,ny=oy+sty; nx!=dx||ny!=dy2; nx+=stx,ny+=sty) if(cells[ny*BW+nx]){ ok=0; break; } }
        }
        if(ok) visit(cells,Y,vs,ds);
        /* capture: the piece on d belonged to side and is back in side's hand */
        int hm=handmask(cells,side);
        for(int et=0;et<4;et++) if(hm&(1<<et)){
          int maxd=(et==3)?2:1;
          for(int ed=0;ed<maxd;ed++){
            int e=mkcell(side,et,et==3?ed:0);
            if(!celllegal(e,d)) continue;
            cells[d]=e;
            int cok=0;
            if(ty==0){ int ax=abs(ox-dx), ay=abs(oy-dy2); cok=(ax==1&&ay==2)||(ax==2&&ay==1); }
            else if(ty==1||ty==2){ int stx=0,sty=0;
              if(ty==2){ if(dx==ox) sty=dy2>oy?1:-1; else if(dy2==oy) stx=dx>ox?1:-1; }
              else { if(abs(dx-ox)==abs(dy2-oy)){ stx=dx>ox?1:-1; sty=dy2>oy?1:-1; } }
              cok=(stx||sty);
              if(cok){ for(int nx=ox+stx,ny=oy+sty; nx!=dx||ny!=dy2; nx+=stx,ny+=sty) if(cells[ny*BW+nx]){ cok=0; break; } } }
            else { int f=cdir(cd)==0?1:-1; cok=(dy2-oy==f)&&abs(dx-ox)==1; }
            if(cok) visit(cells,Y,vs,ds);
          }
        }
        cells[d]=cd; cells[o]=0;
      } else {
        for(int dd=0;dd<2;dd++){
          if(!celllegal(mkcell(Y,3,dd),o)) continue;
          int ndy=cdir(cd), f=dd==0?1:-1;
          /* forward step, no capture */
          if(dy2-oy==f && dx==ox && turn(dd,d)==ndy){
            cells[o]=mkcell(Y,3,dd); cells[d]=0; visit(cells,Y,vs,ds); cells[d]=cd; cells[o]=0;
          }
          /* diagonal capture */
          if(dy2-oy==f && abs(dx-ox)==1 && turn(dd,d)==ndy){
            int hm=handmask(cells,side);
            for(int et=0;et<4;et++) if(hm&(1<<et)){
              int maxd=(et==3)?2:1;
              for(int ed=0;ed<maxd;ed++){
                int e=mkcell(side,et,et==3?ed:0);
                if(!celllegal(e,d)) continue;
                cells[o]=mkcell(Y,3,dd); cells[d]=e; visit(cells,Y,vs,ds); cells[d]=cd; cells[o]=0;
              } }
          }
        }
      }
    }
  }
}

static void fmt_cells(const int*c,char*buf){
  char*p=buf; p+=sprintf(p,"B"); for(int i=0;i<NS;i++) p+=sprintf(p,"%2d,",c[i]); *p=0;
}
/* print one canonical representative, compared as text so an outside program
   can reproduce the same choice without knowing this program's ranking */
static void print_state(const int*c,int side,int v,int d){
  int m[NS]; mirror_cells(c,m);
  char a[8*NS+8], b[8*NS+8]; fmt_cells(c,a); fmt_cells(m,b);
  size_t la=strlen(a), lb=strlen(b);
  sprintf(a+la," %d",side); sprintf(b+lb," %d",1-side);
  if(strcmp(a,b)<=0) printf("%s %d %d\n",a,v,d);
  else printf("%s %d %d\n",b,v,d);
}
/* ---------- the opening: three placements a side, then hand off to the table ----------
   Nothing moves and nothing is captured during the opening, so the number of a
   colour's pieces on the board is the number it has placed, and the board alone
   says whose placement it is.  A board with three pieces a side is read straight
   out of the solved table.  A pawn placed from hand always faces the opponent
   (and arrives turned on its far rank), so every square offers exactly four
   placement choices whatever the square: knight, bishop, rook, pawn. */
#define OPLY 6
static u64 onode[OPLY+2], ohandoff;

typedef struct { u64 k; int v; } OEnt;
static OEnt *om; static size_t omask;
static void om_init(size_t n){ size_t s=1; while(s<n) s<<=1; omask=s-1;
  om=calloc(s,sizeof(OEnt)); if(!om){ fprintf(stderr,"opening memo failed\n"); exit(1);} }
static int om_get(u64 k,int*v){ size_t i=k&omask; while(om[i].k){ if(om[i].k==k+1){ *v=om[i].v; return 1; } i=(i+1)&omask; } return 0; }
static void om_put(u64 k,int v){ size_t i=k&omask; while(om[i].k){ if(om[i].k==k+1){ om[i].v=v; return; } i=(i+1)&omask; } om[i].k=k+1; om[i].v=v; }

/* value from the side to move: +1 win, 0 draw, -1 loss; *od = plies to the result */
static int plval(const int*c,int side,int*od){
  int n[2]={0,0};
  for(int s=0;s<NS;s++) if(c[s]) n[ccol(c[s])]++;
  if(winner(c)>=0){ *od=0; return -1; }
  if(n[0]>=3&&n[1]>=3){
    u64 id=slot_of(c,side,NULL); int v=val[id]; *od=dist[id]; ohandoff++;
    return v==WIN?1:(v==LOSS?-1:0);
  }
  u64 r=rank_board(c); int got;
  if(om_get(r,&got)){ *od=got&255; return (got>>8)-1; }
  int ply=n[0]+n[1]; if(ply<OPLY+2) onode[ply]++;
  int hm=handmask(c,side), best=-2, bd=0, bdmin=255, ch[NS];
  for(int s=0;s<NS;s++){ if(c[s]) continue;
    for(int t=0;t<4;t++){ if(!(hm>>t&1)) continue;
      memcpy(ch,c,sizeof ch);
      ch[s]=mkcell(side,t,t==3?turn(side==0?0:1,s):0);
      int d2=0, v=plval(ch,1-side,&d2);
      if(-v>best||(-v==best&&d2+1>bd)){ best=-v; bd=d2+1; }
      if(best==1&&d2+1<bdmin) bdmin=d2+1; } }
  if(bdmin==255) bdmin=bd;
  om_put(r,(best+1)*256+bd); *od=bd;
  return best;
}

static void run_opening(void){
  int cells[NS]; for(int s=0;s<NS;s++) cells[s]=0;
  om_init(1u<<25);
  int d=0, v=plval(cells,0,&d);
  printf("opening: value=%s longest_optimal_plies=%d\n",
    v==1?"first player wins":v==0?"draw":"first player loses", d);
  printf("opening nodes:");
  for(int p=0;p<=OPLY;p++) printf(" %llu",(unsigned long long)onode[p]);
  u64 tot=0; for(int p=0;p<=OPLY;p++) tot+=onode[p];
  printf("  internal_total=%llu handoff=%llu\n",(unsigned long long)tot,(unsigned long long)ohandoff);
}

/* the placement tree's size, without a table: choose i squares and give them i
   distinct pieces, then the other colour on the squares that are left */
static u64 comb(u64 n,u64 k){ u64 r=1; for(u64 i=0;i<k;i++) r=r*(n-i)/(i+1); return r; }
static u64 perm4(u64 k){ u64 r=1; for(u64 i=0;i<k;i++) r*=4-i; return r; }
static void run_opencount(void){
  u64 tot=0, hand=0;
  for(int p=0;p<=5;p++){
    int i=(p+1)/2, j=p/2;             /* white places on even plies, black on odd */
    u64 a=comb(NS,i)*perm4(i), b=comb(NS-i,j)*perm4(j), n=a*b;
    tot+=n; printf("ply %d pieces %d+%d boards=%llu\n",p,i,j,(unsigned long long)n);
  }
  hand=(u64)(comb(NS,3)*perm4(3))*(u64)(comb(NS-3,3)*perm4(3));
  printf("placement boards 0..5 = %llu   handoff boards 3v3 = %llu\n",
    (unsigned long long)tot,(unsigned long long)hand);
}

static void solve_pass(const char*label){
  (void)label;
}
int main(int argc,char**argv){
  int dump=0,opening=0,opencount=0; long auditn=-1;
  for(int i=1;i<argc;i++){ if(!strcmp(argv[i],"--dump")) dump=1; if(!strcmp(argv[i],"--audit")) auditn=(i+1<argc)?atol(argv[i+1]):0;
    if(!strcmp(argv[i],"--opening")) opening=1; if(!strcmp(argv[i],"--opencount")) opencount=1; }
  build_ctab(); B=Ctab[0][255];
  if(opencount){ run_opencount(); return 0; }
  int cells[NS],m[NS];
  if(argc>=2&&!strcmp(argv[1],"--predaudit")){
    checkmode=1; val=calloc(2*B,1); rem=calloc(2*B,1); dist=calloc(2*B,1);
    qrank=malloc(16); qside=malloc(16); qcap=16;
    u64 np=0;
    for(u64 r=0;r<B;r++){ unrank_board(r,cells); mirror_cells(cells,m); u64 rm=rank_board(m);
      int fixed=(r==rm); if(!fixed&&r>rm) continue;
      for(int side=0;side<2;side++){ if(fixed&&side==1) continue;
        memcpy(cur_child,cells,sizeof cells); cur_child_side=side; preds(cells,side,UNK,0); np++; } }
    printf("predaudit: states=%llu badpreds=%llu\n",(unsigned long long)np,(unsigned long long)nbadpred);
    return 0;
  }
  if(argc>=2&&!strcmp(argv[1],"--counteraudit")){
    long stride=(argc>=3)?atol(argv[2]):1; static int out[512][NS];
    u64 checked=0,bad=0;
    for(u64 r=0;r<B;r+=stride){
      unrank_board(r,cells); mirror_cells(cells,m); u64 rm=rank_board(m);
      int fixed=(r==rm); if(!fixed&&r>rm) continue;
      for(int side=0;side<2;side++){ if(fixed&&side==1) continue;
        int n=gen(cells,side,out), k=count_moves(cells,side);
        if(rank_board(cells)!=r){ bad++; printf("ROUNDTRIP FAIL %llu\n",(unsigned long long)r); }
        int mm[NS],mmm[NS]; mirror_cells(cells,mm); mirror_cells(mm,mmm);
        for(int j=0;j<NS;j++) if(mmm[j]!=cells[j]){ bad++; printf("MIRROR INVOLUTION FAIL %llu\n",(unsigned long long)r); break; }
        if(n!=k){ bad++; if(bad<4){ printf("COUNTER FAIL board:"); for(int j=0;j<NS;j++) printf("%2d,",cells[j]); printf(" side=%d gen=%d count=%d\n",side,n,k); } }
        checked++; } }
    printf("counteraudit: checked=%llu mismatch=%llu\n",(unsigned long long)checked,(unsigned long long)bad);
    return 0;
  }
  if(argc>=4&&!strcmp(argv[1],"--moves")){
    int c2[NS]; char*p=argv[2];
    for(int i=0;i<NS;i++){ c2[i]=strtol(p,&p,10); if(*p==',') p++; }
    int side=atoi(argv[3]); static int out[512][NS]; int n=gen(c2,side,out);
    char buf[8*NS+8]; for(int i=0;i<n;i++){ fmt_cells(out[i],buf); printf("%s\n",buf); } return 0;
  }
  printf("boards=%llu  arrays=3 x %llu bytes\n",(unsigned long long)B,(unsigned long long)(2*B));
  fflush(stdout);
  val=calloc(2*B,1); rem=calloc(2*B,1); dist=calloc(2*B,1);
  if(!val||!rem||!dist){ fprintf(stderr,"alloc failed\n"); return 1; }
  u64 ncanon=0,nfix=0,nterm=0,nzero=0,nhave=0;
  for(u64 r=0;r<B;r++){
    unrank_board(r,cells); mirror_cells(cells,m); u64 rm=rank_board(m);
    int fixed=(r==rm); if(!fixed&&r>rm) continue;
    if(fixed) nfix++; else ncanon++;
    for(int side=0;side<2;side++){
      if(fixed&&side==1) continue;
      u64 id=fixed?2*r:2*r+side; nhave++;
      if(winner(cells)>=0){ val[id]=LOSS; rem[id]=0; dist[id]=0; nterm++; qpush((u32)r,(u8)(id&1)); }
      else { int k=count_moves(cells,side); rem[id]=(u8)k; if(!k) nzero++; }
    }
    if((r&0xFFFFFF)==0){ fprintf(stderr,"\rinit %llu/%llu",(unsigned long long)r,(unsigned long long)B); fflush(stderr); }
  }
  printf("canonical_boards=%llu fixed_boards=%llu states=%llu terminal=%llu zero_move_nonterminal=%llu\n",
    (unsigned long long)ncanon,(unsigned long long)nfix,(unsigned long long)nhave,(unsigned long long)nterm,(unsigned long long)nzero);
  fflush(stdout);
  while(qhead<qtail){
    u32 r=qrank[qhead]; u8 sd=qside[qhead]; qhead++;
    u64 id=2*(u64)r+sd;
    unrank_board(r,cells);
    preds(cells,sd,val[id],dist[id]);
    if((qhead&0xFFFFFF)==0){ fprintf(stderr,"\rretro %zu/%zu",qhead,qtail); fflush(stderr); }
  }
  printf("retrograde done, queue=%zu\n",qtail);
  u64 cw=0,cl=0,cd=0,maxd=0;
  for(u64 r=0;r<B;r++){
    unrank_board(r,cells); mirror_cells(cells,m); u64 rm=rank_board(m);
    int fixed=(r==rm); if(!fixed&&r>rm) continue;
    for(int side=0;side<2;side++){ if(fixed&&side==1) continue;
      u64 id=fixed?2*r:2*r+side;
      if(val[id]==WIN) cw++; else if(val[id]==LOSS) cl++; else cd++;
      if(dist[id]>maxd) maxd=dist[id];
      if(dump) print_state(cells,side,val[id],dist[id]);
    }
  }
  printf("W=%llu L=%llu D=%llu sum=%llu maxdist=%llu\n",(unsigned long long)cw,(unsigned long long)cl,(unsigned long long)cd,(unsigned long long)(cw+cl+cd),(unsigned long long)maxd);
  if(opening) run_opening();
  if(auditn>=0){
    /* pull audit: regenerate every successor and check the minimax equation
       without using the predecessor generator or any counter */
    long stride=auditn? (long)(B/(u64)auditn)+1 : 1;
    u64 checked=0,bad=0,badcnt=0; static int out[512][NS];
    for(u64 r=0;r<B;r+=stride){
      unrank_board(r,cells); mirror_cells(cells,m); u64 rm=rank_board(m);
      int fixed=(r==rm); if(!fixed&&r>rm) continue;
      for(int side=0;side<2;side++){ if(fixed&&side==1) continue;
        u64 id=fixed?2*r:2*r+side; if(checkmode) break;
        int n=gen(cells,side,out);
        int anyloss=0,allwin=n>0;
        for(int i2=0;i2<n;i2++){ int v2=winner(out[i2])>=0?LOSS:val[slot_of(out[i2],1-side,NULL)];
          if(v2==LOSS) anyloss=1; if(v2!=WIN) allwin=0; }
        int want = (winner(cells)>=0)?LOSS : anyloss?WIN : allwin?LOSS : UNK;
        if(want!=val[id]){ if(bad<4){ printf("AUDIT FAIL board:"); for(int j=0;j<NS;j++) printf("%2d,",cells[j]); printf(" side=%d got=%d want=%d\n",side,val[id],want);} bad++; }
        checked++;
      }
    }
    printf("audit: checked=%llu value_mismatch=%llu counter_mismatch=%llu\n",(unsigned long long)checked,(unsigned long long)bad,(unsigned long long)badcnt);
  }
  return 0;
}
