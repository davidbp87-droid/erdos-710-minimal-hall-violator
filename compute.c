// Exact f(n) verification and minimal Hall violator size h(n) for Erdos #710.
// For given n,F: bipartite graph left k=1..n, right values in (n, n+F') open interval.
// HK matching; DM alternating reachable set from free left vertices.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

static int n, R; // left 1..n, right index 0..R-1 value n+1+idx
static int *head,*to,*nxt,ecnt,ecap;
static int *pairU,*pairV,*dist,*queue_;
static void add_edge(int u,int v){
  if(ecnt>=ecap){ecap=ecap?ecap*2:1<<20; to=realloc(to,ecap*sizeof(int)); nxt=realloc(nxt,ecap*sizeof(int));}
  to[ecnt]=v; nxt[ecnt]=head[u]; head[u]=ecnt++;
}
static void build(int nn,int F){ // interval (n, n+F): values n+1..n+F-1
  n=nn; R=F-1; if(R<0)R=0;
  head=malloc((n+1)*sizeof(int)); for(int i=0;i<=n;i++)head[i]=-1;
  ecnt=0;
  int hi=n+F-1;
  for(int k=1;k<=n;k++){
    int first=((n/k)+1)*k;
    for(int v=first;v<=hi;v+=k) add_edge(k,v-(n+1));
  }
  pairU=calloc(n+1,sizeof(int)); pairV=calloc(R>0?R:1,sizeof(int));
  dist=malloc((n+1)*sizeof(int)); queue_=malloc((n+1)*sizeof(int));
}
static int bfs(void){
  int qh=0,qt=0,found=0;
  for(int u=1;u<=n;u++){ if(!pairU[u]){dist[u]=0;queue_[qt++]=u;} else dist[u]=-1; }
  while(qh<qt){
    int u=queue_[qh++];
    for(int e=head[u];e!=-1;e=nxt[e]){
      int v=to[e]; int pu=pairV[v];
      if(pu && dist[pu]<0){dist[pu]=dist[u]+1; queue_[qt++]=pu;}
      if(!pu) found=1;
    }
  }
  return found;
}
static int dfs(int u){
  for(int e=head[u];e!=-1;e=nxt[e]){
    int v=to[e]; int pu=pairV[v];
    if(!pu || (dist[pu]==dist[u]+1 && dfs(pu))){
      pairU[u]=v+1; pairV[v]=u; return 1;
    }
  }
  dist[u]=-1; return 0;
}
// Note: dfs above is Kuhn-like within BFS layers; correctness: standard HK variant may revisit.
// To guarantee correctness we instead run plain Kuhn with ordering if HK result < expected check externally.
static int matching(void){
  int m=0;
  // greedy first: large k first (few multiples)
  for(int k=n;k>=1;k--){
    for(int e=head[k];e!=-1;e=nxt[e]){int v=to[e]; if(!pairV[v]){pairV[v]=k;pairU[k]=v+1;m++;break;}}
  }
  // Kuhn augment for remaining, visited right timestamps
  int *vis=calloc(R>0?R:1,sizeof(int)); int token=0;
  // iterative recursion via function below not possible; use recursive helper through global
  // We'll do simple DFS recursion using a separate routine via stack simulation is complex;
  // instead call augment() defined as nested via global function pointer not available.
  // Fallback: repeated BFS augmenting path search (Edmonds-Karp style) - simple and exact.
  int *parR=malloc((R>0?R:1)*sizeof(int));
  int *parL=malloc((n+1)*sizeof(int));
  int *q=malloc((n+R+2)*sizeof(int));
  while(1){
    // BFS over alternating graph from all free left
    for(int i=0;i<=n;i++)parL[i]=-2;
    for(int i=0;i<R;i++)parR[i]=-2;
    int qh=0,qt=0;
    for(int u=1;u<=n;u++) if(!pairU[u]){parL[u]=-1;q[qt++]=u;}
    int target=-1;
    while(qh<qt && target<0){
      int u=q[qh++];
      for(int e=head[u];e!=-1;e=nxt[e]){
        int v=to[e];
        if(pairU[u]==v+1) continue;
        if(parR[v]!=-2) continue;
        parR[v]=u;
        if(!pairV[v]){target=v;break;}
        int pu=pairV[v];
        if(parL[pu]==-2){parL[pu]=v;q[qt++]=pu;}
      }
    }
    if(target<0) break;
    int v=target;
    while(v>=0){
      int u=parR[v];
      int prev = parL[u]; // right vertex matched to u before, or -1
      pairV[v]=u; pairU[u]=v+1;
      v=prev;
    }
    m++;
  }
  free(vis);free(parR);free(parL);free(q);
  return m;
}
static void free_graph(void){free(head);free(pairU);free(pairV);free(dist);free(queue_);}
// DM reachable set; assumes matching computed. Returns |Z_L|, sets *zr=|Z_R|, *freeleft
static int dm(int *zr,int *freeleft){
  char *seenL=calloc(n+1,1),*seenR=calloc(R>0?R:1,1);
  int *q=malloc((n+R+2)*sizeof(int)); int qh=0,qt=0;
  *freeleft=0;
  for(int u=1;u<=n;u++) if(!pairU[u]){seenL[u]=1;q[qt++]=u;(*freeleft)++;}
  // encode right as -(v+1)
  while(qh<qt){
    int x=q[qh++];
    if(x>0){ int u=x;
      for(int e=head[u];e!=-1;e=nxt[e]){int v=to[e]; if(pairU[u]==v+1)continue; if(!seenR[v]){seenR[v]=1;q[qt++]=-(v+1);}}
    } else { int v=-x-1; int u=pairV[v]; if(u && !seenL[u]){seenL[u]=1;q[qt++]=u;} }
  }
  int zl=0,zrr=0; for(int u=1;u<=n;u++)zl+=seenL[u]; for(int v=0;v<R;v++)zrr+=seenR[v];
  // verify neighbors of Z_L exactly Z_R
  char *nb=calloc(R>0?R:1,1);
  for(int u=1;u<=n;u++) if(seenL[u]) for(int e=head[u];e!=-1;e=nxt[e]) nb[to[e]]=1;
  int nbc=0; for(int v=0;v<R;v++){nbc+=nb[v]; if(nb[v]!=seenR[v]){fprintf(stderr,"DM neighbor mismatch n=%d\n",n);exit(1);}}
  if(nbc!=zrr){fprintf(stderr,"DM count mismatch\n");exit(1);}
  *zr=zrr;
  free(seenL);free(seenR);free(q);free(nb);
  return zl;
}
int main(int argc,char**argv){
  // modes: table bfile Nmax out ; single n (binary search f) ; check n F
  if(argc>=2 && !strcmp(argv[1],"table")){
    FILE*f=fopen(argv[2],"r"); int Nmax=atoi(argv[3]); FILE*out=fopen(argv[4],"w");
    int nn,F;
    fprintf(out,"n f h\n");
    while(fscanf(f,"%d %d",&nn,&F)==2){
      if(nn>Nmax)break;
      build(nn,F); int mF=matching(); free_graph();
      if(mF!=nn){fprintf(stderr,"n=%d F=%d matching %d != n\n",nn,F,mF);return 1;}
      int h;
      if(F-1>=1){ build(nn,F-1); int m=matching(); int zr,fl; h=dm(&zr,&fl);
        if(m!=nn-1||fl!=1||h!=zr+1){fprintf(stderr,"n=%d m=%d fl=%d h=%d zr=%d\n",nn,m,fl,h,zr);return 1;}
        free_graph();
      } else h=1;
      fprintf(out,"%d %d %d\n",nn,F,h);
      if(nn%1000==0){fprintf(stderr,"done %d\n",nn);fflush(out);}
    }
    fclose(f);fclose(out); return 0;
  }
  if(argc>=3 && !strcmp(argv[1],"single")){
    int nn=atoi(argv[2]);
    int lo=nn+1, hi=4*nn+10; // f in (lo-1, hi] search min F with matching n; assume hi works check
    build(nn,hi); int mh=matching(); free_graph();
    if(mh!=nn){fprintf(stderr,"hi fails %d\n",mh);return 1;}
    while(lo<hi){int mid=(lo+hi)/2; build(nn,mid); int m=matching(); free_graph(); if(m==nn)hi=mid; else lo=mid+1;}
    int F=lo;
    build(nn,F-1); int m=matching(); int zr,fl; int h=dm(&zr,&fl); free_graph();
    printf("%d %d %d matching_below=%d zr=%d free=%d\n",nn,F,h,m,zr,fl);
    return 0;
  }
  fprintf(stderr,"usage\n"); return 2;
}
