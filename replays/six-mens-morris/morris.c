/* six-mens-morris solver, independent implementation.
 *
 * Board: two concentric squares joined at the four side-midpoints, 16 points,
 * no diagonals. 8 mills (three in a row along a side of either square).
 * Rules implemented, read from data/games/six-mens-morris.yaml in
 * github.com/brianhliou/solved-games:
 *   - MEN men a side. A placement phase, men placed on empty points in turn
 *     (white first), then a movement phase: a man slides to an adjacent empty point.
 *   - Completing a mill removes one enemy man, one not itself in a mill unless
 *     all enemy men are in mills. Removing a man is mandatory when a mill completes.
 *   - No flying: a side reduced to three men still moves one step at a time.
 *   - A side loses when it falls below three men (men on the board plus men still
 *     to place), or when it is to move and has no legal move.
 *
 * State space: board3 = sum over the 16 points of digit(p) * 3^p, digit 1 = white,
 * 2 = black, so 3^16 = 43,046,721 boards. A placement position is (stage T, board3):
 * after T placements the hands are MEN - ceil(T/2) and MEN - floor(T/2), so T and the
 * board determine everything. A movement position is (board3, side to move).
 *
 * Method: forward reachability for the counts; for the movement phase a retrograde
 * fixpoint from terminal losses using reverse-move predecessor generation; for the
 * placement phase a backward pass over the stages (each stage only moves to T+1).
 * Values are for the player to move: WIN, DRAW or LOSS.
 *
 * Build and run:   gcc -O2 -std=c11 -o morris morris.c -DMEN=6 && ./morris
 *                  MEN may be 4, 5 or 6. Peak memory about 430 MB at MEN=6,
 *                  one thread, about 20 s on the machine this was written on.
 *
 * Alious, 2026-12-27. Written from the rules above, not from another solver.
 */
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define NP 16
#define NBASE 43046721                 /* 3^16 */
#ifndef MEN
#define MEN 6
#endif
#define NM (2*MEN)                     /* placement stages */

enum { UNKNOWN=0, WIN=1, LOSS=2, DRAW=3 };

static int adj[NP];
static int millmask[8];
static int millof[NP][3], nmillof[NP];
static int pow3[17];
static int SW[65536];                  /* SW[mask] = sum of 3^p over p in mask */
static uint16_t TW[4][81], TB[4][81];

static double now(void){
    struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t);
    return t.tv_sec + 1e-9*t.tv_nsec;
}

/* point 0..7 = outer ring in cycle order (0,2,4,6 corners; 1,3,5,7 midpoints)
   point 8..15 = inner ring in cycle order, same convention
   spokes join 1-9, 3-11, 5-13, 7-15 */
static void init_tables(void){
    pow3[0]=1; for(int i=1;i<=16;i++) pow3[i]=pow3[i-1]*3;
    int r1[8]={0,1,2,3,4,5,6,7}, r2[8]={8,9,10,11,12,13,14,15};
    for(int i=0;i<8;i++){
        int a=r1[i], b=r1[(i+1)%8]; adj[a]|=1<<b; adj[b]|=1<<a;
        a=r2[i]; b=r2[(i+1)%8];     adj[a]|=1<<b; adj[b]|=1<<a;
    }
    int sp[4][2]={{1,9},{3,11},{5,13},{7,15}};
    for(int i=0;i<4;i++){ adj[sp[i][0]]|=1<<sp[i][1]; adj[sp[i][1]]|=1<<sp[i][0]; }
    int mm[8][3]={{0,1,2},{2,3,4},{4,5,6},{6,7,0},{8,9,10},{10,11,12},{12,13,14},{14,15,8}};
    for(int i=0;i<8;i++){
        millmask[i]=(1<<mm[i][0])|(1<<mm[i][1])|(1<<mm[i][2]);
        for(int j=0;j<3;j++){ int p=mm[i][j]; millof[p][nmillof[p]++]=i; }
    }
    for(int k=0;k<4;k++) for(int d=0;d<81;d++){
        int w=0,b=0,x=d;
        for(int j=0;j<4;j++){ int v=x%3; x/=3; int p=4*k+j;
            if(v==1) w|=1<<p; else if(v==2) b|=1<<p; }
        TW[k][d]=(uint16_t)w; TB[k][d]=(uint16_t)b;
    }
    for(int m=0;m<65536;m++){
        int s=0;
        for(int p=0;p<16;p++) if((m>>p)&1) s+=pow3[p];
        SW[m]=s;
    }
}

static inline void decode(int b3,int *W,int *B){
    int d0=b3%81, r=b3/81, d1=r%81; r/=81; int d2=r%81, d3=r/81;
    *W=TW[0][d0]|TW[1][d1]|TW[2][d2]|TW[3][d3];
    *B=TB[0][d0]|TB[1][d1]|TB[2][d2]|TB[3][d3];
}
static inline int inmill(int p,int mask){
    for(int i=0;i<nmillof[p];i++){ int mm=millmask[millof[p][i]]; if((mask&mm)==mm) return 1; }
    return 0;
}
static inline int millsmen(int mask){          /* men sitting in a completed mill */
    int r=0;
    for(int i=0;i<8;i++){ int mm=millmask[i]; if((mask&mm)==mm) r|=mm; }
    return r;
}

static uint8_t *reach_stage, *reach_mv, *term_mv;
static inline int bit_get(const uint8_t *bs,long i){ return (bs[i>>3]>>(i&7))&1; }
static inline void bit_set(uint8_t *bs,long i){ bs[i>>3] |= (uint8_t)(1<<(i&7)); }
static long bit_count(const uint8_t *bs,long nbits){
    long c=0,nb=nbits>>3;
    for(long i=0;i<nb;i++) c+=__builtin_popcount(bs[i]);
    for(long i=nb<<3;i<nbits;i++) c+=bit_get(bs,i);
    return c;
}

/* children of a movement position. out[k] is a child board3, or -B when the move
   captures the enemy below three men: the game ends, so there is no child state. */
static int genmv(int b3,int W,int B,int mover,int *out){
    int movmask=(mover==1)?W:B, oppmask=(mover==1)?B:W;
    int empty=(~(W|B))&0xFFFF, n=0, m=movmask, md=mover, od=3-mover;
    while(m){
        int p=__builtin_ctz(m); m&=m-1;
        int cand=adj[p]&empty;
        while(cand){
            int q=__builtin_ctz(cand); cand&=cand-1;
            int nm=(movmask^(1<<p))|(1<<q);
            int base=b3 - md*pow3[p] + md*pow3[q];
            if(inmill(q,nm)){
                int targets=oppmask & ~millsmen(oppmask);
                if(!targets) targets=oppmask;
                if(!oppmask){ out[n++]=base; continue; }
                int t=targets;
                while(t){
                    int r=__builtin_ctz(t); t&=t-1;
                    int child=base - od*pow3[r];
                    if(__builtin_popcount(oppmask^(1<<r))<3){ out[n++]=-(child+1); continue; }
                    out[n++]=child;
                }
            } else out[n++]=base;
        }
    }
    return n;
}

/* children of a placement position at stage T. handopp = the opponent's men in hand */
static int genplace(int b3,int W,int B,int mover,int handopp,int *out){
    int movmask=(mover==1)?W:B, oppmask=(mover==1)?B:W;
    int empty=(~(W|B))&0xFFFF, n=0, e=empty, md=mover, od=3-mover;
    while(e){
        int p=__builtin_ctz(e); e&=e-1;
        int nm=movmask|(1<<p);
        int base=b3 + md*pow3[p];
        if(inmill(p,nm)){
            int targets=oppmask & ~millsmen(oppmask);
            if(!targets) targets=oppmask;
            if(!oppmask){ out[n++]=base; continue; }
            int t=targets;
            while(t){
                int r=__builtin_ctz(t); t&=t-1;
                int child=base - od*pow3[r];
                if(handopp + __builtin_popcount(oppmask^(1<<r)) < 3){ out[n++]=-(child+1); continue; }
                out[n++]=child;
            }
        } else out[n++]=base;
    }
    return n;
}

/* predecessors of movement position (W,B,side). A predecessor has the other side
   to move and reaches (W,B,side) in one legal move. out[] = board3 + side*NBASE. */
static int genpred(int W,int B,int side,int *out){
    int mover=(side==0)?W:B;        /* to move in the given position */
    int other=(side==0)?B:W;        /* the side that has just moved */
    int empty=(~(W|B))&0xFFFF, n=0;
    int t=other;
    while(t){
        int y=__builtin_ctz(t); t&=t-1;               /* where the man landed */
        int otherBase=other^(1<<y);
        int formed_a_mill=inmill(y,other);
        int e=empty & adj[y];                          /* it slid in from a neighbour */
        while(e){
            int x=__builtin_ctz(e); e&=e-1;
            int po=otherBase|(1<<x);
            if(__builtin_popcount(po)>MEN || __builtin_popcount(po)<3) continue;
            if(!formed_a_mill){
                int pW=(side==0)?mover:po, pB=(side==0)?po:mover;
                out[n++]=SW[pW]+2*SW[pB]+((side==0)?NBASE:0);
            } else {
                int rr=empty & ~(1<<x);                /* the captured man's old point */
                while(rr){
                    int r=__builtin_ctz(rr); rr&=rr-1;
                    int pm2=mover|(1<<r);
                    if(__builtin_popcount(pm2)>MEN) continue;
                    int allowed = pm2 & ~millsmen(pm2); /* capture legal only outside a mill */
                    if(!allowed) allowed=pm2;            /* unless every man is in one */
                    if(!((allowed>>r)&1)) continue;
                    int pW=(side==0)?pm2:po, pB=(side==0)?po:pm2;
                    out[n++]=SW[pW]+2*SW[pB]+((side==0)?NBASE:0);
                }
            }
        }
    }
    return n;
}

int main(int argc,char **argv){
    int verbose = !(argc>1 && atoi(argv[1])==0);
    double tall=now(), t0=now();
    init_tables();
    int buf[1024];

    /* ---------- A. reachability from the empty board ---------- */
    reach_stage=calloc((size_t)NM,(NBASE+7)/8);
    reach_mv=calloc(1,(2L*NBASE+7)/8);
    term_mv=calloc(1,(2L*NBASE+7)/8);
    if(!reach_stage||!reach_mv||!term_mv){ fprintf(stderr,"alloc A\n"); return 1; }
    bit_set(reach_stage,0);
    for(int T=0;T<NM;T++){
        uint8_t *cur=reach_stage+(size_t)T*(NBASE+7)/8;
        uint8_t *nxt=(T+1<NM)?reach_stage+(size_t)(T+1)*(NBASE+7)/8:NULL;
        int mover=(T%2==0)?1:2;
        int hand_w=MEN-(T+1)/2, hand_b=MEN-T/2;
        int handopp=(mover==1)?hand_b:hand_w;
        long cnt=0;
        for(long w=0;w<(NBASE+7)/8;w++){
            if(!cur[w]) continue;
            for(int bit=0;bit<8;bit++){
                if(!((cur[w]>>bit)&1)) continue;
                long b3l=w*8+bit; if(b3l>=NBASE) break;
                int b3=(int)b3l, W,B; decode(b3,&W,&B);
                int n=genplace(b3,W,B,mover,handopp,buf);
                for(int i=0;i<n;i++){
                    int c=buf[i]; if(c<0) continue;
                    if(nxt) bit_set(nxt,c); else bit_set(reach_mv,(long)c);
                }
                cnt++;
            }
        }
        if(verbose) printf("stage %2d placements made: %ld reachable\n",T,cnt);
    }
    {
        uint32_t *q=malloc(sizeof(uint32_t)*(size_t)(2*NBASE));
        if(!q){ fprintf(stderr,"alloc q\n"); return 1; }
        long qh=0,qt=0;
        for(long i=0;i<2L*NBASE;i++) if(bit_get(reach_mv,i)) q[qt++]=(uint32_t)i;
        while(qh<qt){
            uint32_t idx=q[qh++];
            int side=idx>=NBASE?1:0, b3=(int)(idx-(long)side*NBASE);
            int W,B; decode(b3,&W,&B);
            int n=genmv(b3,W,B,side?2:1,buf);
            for(int i=0;i<n;i++){
                int c=buf[i];
                if(c<0){ bit_set(term_mv,(long)(-c-1)+(long)(side?0:NBASE)); continue; }
                long ci=c+(side?0L:(long)NBASE);
                if(!bit_get(reach_mv,ci)){ bit_set(reach_mv,ci); q[qt++]=(uint32_t)ci; }
            }
        }
        free(q);
    }
    long plcount=0;
    for(int T=0;T<NM;T++) plcount+=bit_count(reach_stage+(size_t)T*(NBASE+7)/8,NBASE);
    long mvcount=bit_count(reach_mv,2L*NBASE);
    long termcount=bit_count(term_mv,2L*NBASE);
    long total=plcount+mvcount+termcount;
    if(verbose){
        printf("reachable: placement %ld + movement %ld + terminal %ld = %ld  [%.1fs]\n",
               plcount,mvcount,termcount,total,now()-t0);
        fflush(stdout);
    }

    /* ---------- B. movement phase: retrograde fixpoint ---------- */
    t0=now();
    uint8_t *val=malloc((size_t)2*NBASE), *cnt=malloc((size_t)2*NBASE);
    uint32_t *queue=malloc(sizeof(uint32_t)*40000000UL);
    if(!val||!cnt||!queue){ fprintf(stderr,"alloc B\n"); return 1; }
    memset(val,255,(size_t)2*NBASE);
    memset(cnt,0,(size_t)2*NBASE);
    long qh=0,qt=0;
    for(long i=0;i<2L*NBASE;i++){
        if(!bit_get(reach_mv,i)) continue;
        int side=(int)(i>=NBASE), b3=(int)(i-(long)side*NBASE);
        int W,B; decode(b3,&W,&B);
        val[i]=UNKNOWN;
        int n=genmv(b3,W,B,side?2:1,buf);
        int win=0,c=0;
        for(int k=0;k<n;k++){ if(buf[k]<0) win=1; else c++; }
        cnt[i]=(uint8_t)c;
        if(win){ val[i]=WIN;  queue[qt++]=(uint32_t)i; }
        else if(c==0){ val[i]=LOSS; queue[qt++]=(uint32_t)i; }
    }
    if(verbose) printf("movement seeds: %ld  [%.1fs]\n",qt,now()-t0);
    while(qh<qt){
        uint32_t idx=queue[qh++];
        int side=(int)(idx>=NBASE), b3=(int)(idx-(long)side*NBASE);
        int W,B; decode(b3,&W,&B);
        int valS=val[idx];
        int np=genpred(W,B,side,buf);
        for(int k=0;k<np;k++){
            long pi=buf[k];
            if(!bit_get(reach_mv,pi) || val[pi]) continue;
            if(valS==LOSS){ val[pi]=WIN; queue[qt++]=(uint32_t)pi; }
            else if(--cnt[pi]==0){ val[pi]=LOSS; queue[qt++]=(uint32_t)pi; }
        }
    }
    long mvW=0,mvD=0,mvL=0;
    for(long i=0;i<2L*NBASE;i++){
        if(!bit_get(reach_mv,i)) continue;
        if(val[i]==UNKNOWN) val[i]=DRAW;
        if(val[i]==WIN) mvW++; else if(val[i]==LOSS) mvL++; else mvD++;
    }
    mvL+=termcount;                                  /* terminal: loss for the side to move */
    free(cnt); free(queue);
    if(verbose) printf("movement: W %ld  D %ld  L %ld (terminal states included)  [%.1fs]\n",mvW,mvD,mvL,now()-t0);

    /* ---------- C. placement stages, backward from the movement phase ---------- */
    t0=now();
    uint8_t *cur=calloc(NBASE,1), *nxtv=calloc(NBASE,1);
    uint8_t *st1=calloc(NBASE,1), *st2=calloc(NBASE,1);
    if(!cur||!nxtv||!st1||!st2){ fprintf(stderr,"alloc C\n"); return 1; }
    long plW=0,plD=0,plL=0;
    for(int T=NM-1;T>=0;T--){
        int mover=(T%2==0)?1:2;
        int hand_w=MEN-(T+1)/2, hand_b=MEN-T/2;
        int handmove=(mover==1)?hand_w:hand_b, handopp=(mover==1)?hand_b:hand_w;
        uint8_t *rg=reach_stage+(size_t)T*(NBASE+7)/8;
        long cw=0,cd=0,cl=0;
        for(long w=0;w<(NBASE+7)/8;w++){
            if(!rg[w]) continue;
            for(int bit=0;bit<8;bit++){
                if(!((rg[w]>>bit)&1)) continue;
                long b3l=w*8+bit; if(b3l>=NBASE) break;
                int b3=(int)b3l, W,B; decode(b3,&W,&B);
                int nmove=(mover==1)?__builtin_popcount(W):__builtin_popcount(B);
                if(handmove+nmove<3){ cur[b3]=LOSS; cl++; continue; }
                int n=genplace(b3,W,B,mover,handopp,buf);
                int win=0, allchildrenwin=1, kids=0;
                for(int k=0;k<n;k++){
                    int c=buf[k];
                    if(c<0){ win=1; break; }
                    int v=(T+1<NM)? nxtv[c] : val[c];   /* stage NM: white to move */
                    if(v==LOSS){ win=1; break; }
                    kids++;
                    if(v!=WIN) allchildrenwin=0;
                }
                if(win){ cur[b3]=WIN; cw++; }
                else if(kids>0 && allchildrenwin){ cur[b3]=LOSS; cl++; }
                else { cur[b3]=DRAW; cd++; }
            }
        }
        plW+=cw; plD+=cd; plL+=cl;
        if(verbose) printf("stage %2d: W %ld  D %ld  L %ld\n",T,cw,cd,cl);
        uint8_t *tmp=cur; cur=nxtv; nxtv=tmp;
        if(T==2) memcpy(st2,nxtv,NBASE);
        if(T==1) memcpy(st1,nxtv,NBASE);
        memset(cur,0,NBASE);
    }

    /* ---------- report ---------- */
    printf("\n=== six men's morris, MEN=%d ===\n",MEN);
    printf("reachable positions        %ld\n",total);
    printf("  placement phase          %ld\n",plcount);
    printf("  movement phase           %ld\n",mvcount);
    printf("  terminal (after capture) %ld\n",termcount);
    printf("wins  (side to move)       %ld\n",plW+mvW);
    printf("draws                      %ld\n",plD+mvD);
    printf("losses                     %ld\n",plL+mvL);
    printf("opening position           %s\n", nxtv[0]==WIN?"WIN":nxtv[0]==LOSS?"LOSS":"DRAW");
    printf("first placements: ");
    for(int p=0;p<16;p++) printf("%s ", st1[pow3[p]]==WIN?"W":st1[pow3[p]]==LOSS?"L":"D");
    printf("\n");
    for(int p=0;p<16;p++){
        int win=0,draw=0,lose=0;
        for(int q=0;q<16;q++){
            if(q==p) continue;
            int v=st2[pow3[p]+2*pow3[q]];
            if(v==WIN) win++; else if(v==LOSS) lose++; else draw++;
        }
        printf("white opens %2d (%s): black's replies -> white wins %d, draws %d, white loses %d\n",
               p, (p<8? (p%2==0?"outer corner":"outer midpoint") : (p%2==0?"inner corner":"inner midpoint")),
               win,draw,lose);
    }
    printf("[%.1fs total]\n",now()-tall);
    return 0;
}
