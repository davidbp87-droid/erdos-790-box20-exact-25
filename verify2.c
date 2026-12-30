/* Independent checker for Erdos #790 box result.
   Enumerates sum-free 7-subsets of [LO,HI] from the literal definition,
   then DPLL with unit propagation + cardinality proves no TARGET-subset
   of the box avoids containing one (or finds one). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXV 64
#define MAXC 200000
int LO,HI,NV,TARGET;
int clauses[MAXC][7]; int NC=0;
int occ[MAXV][MAXC]; int occn[MAXV];
int state[MAXV]; int selc[MAXC]; int undc[MAXC];
int sel_total, und_total;
long long nodes=0;
int is_sf(int*B,int m){
  for(int i=0;i<m;i++){int a=B[i];int o[16],t=0;
    for(int j=0;j<m;j++)if(j!=i)o[t++]=B[j];
    for(int mask=0;mask<(1<<t);mask++){
      if(__builtin_popcount((unsigned)mask)<2)continue;
      int s=0;for(int j=0;j<t;j++)if(mask>>j&1)s+=o[j];
      if(s==a)return 0;}}
  return 1;
}
int chosen[7];
void gen(int start,int depth){
  if(depth==7){ if(is_sf(chosen,7)){for(int i=0;i<7;i++)clauses[NC][i]=chosen[i]-LO;NC++;} return; }
  for(int x=start;x<=HI-(6-depth);x++){chosen[depth]=x;gen(x+1,depth+1);}
}
int trail[MAXV]; int tn;
int queue[20000000]; int qh,qt; char inq[MAXC];
void assign_var(int v,int val){
  state[v]=val; trail[tn++]=v; und_total--; if(val)sel_total++;
  for(int i=0;i<occn[v];i++){int c=occ[v][i]; undc[c]--; if(val)selc[c]++;
    if(!inq[c]){inq[c]=1;queue[qt++]=c;}}
}
void undo_to(int mark){
  while(tn>mark){int v=trail[--tn]; int val=state[v];
    for(int i=0;i<occn[v];i++){int c=occ[v][i]; undc[c]++; if(val)selc[c]--;}
    state[v]=-1; und_total++; if(val)sel_total--;}
}
int propagate(void){
  while(1){
    while(qh<qt){int c=queue[qh++]; inq[c]=0;
      if(selc[c]==7) return 0;
      if(selc[c]==6&&undc[c]==1){
        for(int j=0;j<7;j++){int v=clauses[c][j]; if(state[v]<0){assign_var(v,0);break;}}
      }
    }
    if(sel_total>TARGET||sel_total+und_total<TARGET) return 0;
    if(und_total>0&&sel_total==TARGET){
      for(int i=0;i<NV;i++) if(state[i]<0)assign_var(i,0);
      continue;
    }
    if(und_total>0&&sel_total+und_total==TARGET){
      for(int i=0;i<NV;i++) if(state[i]<0)assign_var(i,1);
      continue;
    }
    break;
  }
  return 1;
}
int order[MAXV];
int dpll(void){
  nodes++;
  int mark=tn;
  /* seed queue with all clauses that may be unit/conflicting: those touched
     since parent are already processed; at root seed all */
  if(nodes==1){for(int c=0;c<NC;c++){inq[c]=1;queue[qt++]=c;}}
  if(!propagate()){undo_to(mark);qh=qt=0;memset(inq,0,NC);return 0;}
  if(sel_total==TARGET){
    printf("WITNESS:");for(int i=0;i<NV;i++)if(state[i]==1)printf(" %d",i+LO);printf("\n");
    undo_to(mark);return 1;
  }
  int v=-1; for(int i=0;i<NV;i++)if(state[order[i]]<0){v=order[i];break;}
  if(v<0){undo_to(mark);return 0;}
  for(int val=0;val<=1;val++){
    int m2=tn;
    assign_var(v,val);
    if(dpll()){undo_to(mark);return 1;}
    undo_to(m2);
  }
  undo_to(mark);return 0;
}
int main(int argc,char**argv){
  LO=atoi(argv[1]);HI=atoi(argv[2]);TARGET=atoi(argv[3]);NV=HI-LO+1;
  gen(LO,0);
  printf("box [%d,%d] sum-free 7-subsets (clauses) = %d\n",LO,HI,NC);fflush(stdout);
  for(int c=0;c<NC;c++){undc[c]=7;for(int j=0;j<7;j++){int v=clauses[c][j];occ[v][occn[v]++]=c;}}
  for(int i=0;i<NV;i++){state[i]=-1;order[i]=i;}
  for(int i=0;i<NV;i++)for(int j=i+1;j<NV;j++)if(occn[order[j]]>occn[order[i]]){int t=order[i];order[i]=order[j];order[j]=t;}
  und_total=NV;sel_total=0;tn=0;
  int sat=dpll();
  printf("target %d: %s (dpll nodes %lld)\n",TARGET,sat?"SAT":"UNSAT",nodes);
  return sat?1:0;
}
