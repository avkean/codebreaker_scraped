#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2")
#include <bits/stdc++.h>
using namespace std;

// Fast I/O
namespace IO {
    char buf[1<<22]; int bufPos, bufLen;
    inline char gc() {
        if (bufPos == bufLen) { bufLen = fread(buf,1,sizeof(buf),stdin); bufPos=0; }
        return bufPos<bufLen ? buf[bufPos++] : EOF;
    }
    inline long long ri() {
        long long x=0; char c=gc();
        while(c<'0'||c>'9') c=gc();
        while(c>='0'&&c<='9') { x=x*10+(c-'0'); c=gc(); }
        return x;
    }
    char obuf[1<<22]; int opos;
    inline void flush() { fwrite(obuf,1,opos,stdout); opos=0; }
    inline void wi(long long x) {
        if(opos>=(1<<22)-25) flush();
        if(x<0){obuf[opos++]='-';x=-x;}
        if(x==0){obuf[opos++]='0';obuf[opos++]='\n';return;}
        char tmp[20]; int len=0;
        while(x){tmp[len++]='0'+x%10;x/=10;}
        for(int i=len-1;i>=0;i--) obuf[opos++]=tmp[i];
        obuf[opos++]='\n';
    }
}

static const int MAXN = 1000006;

// Graph
int head[MAXN], nxt[2*MAXN], to_[2*MAXN], ecnt;
inline void addEdge(int u, int v) {
    to_[++ecnt]=v; nxt[ecnt]=head[u]; head[u]=ecnt;
    to_[++ecnt]=u; nxt[ecnt]=head[v]; head[v]=ecnt;
}

// HLD
int par[MAXN], dep[MAXN], sz[MAXN], heavy[MAXN];
int pos_[MAXN], head_chain[MAXN], node_at[MAXN];
int timer_hld, n, q;
long long a[MAXN];

static int order_buf[MAXN];

void dfs_size() {
    static int stk[MAXN];
    int top=0, ord=0;
    stk[top++]=1; par[1]=0; dep[1]=0;
    while(top>0){
        int u=stk[--top];
        order_buf[ord++]=u;
        for(int e=head[u];e;e=nxt[e]){
            int v=to_[e];
            if(v!=par[u]){par[v]=u;dep[v]=dep[u]+1;stk[top++]=v;}
        }
    }
    for(int i=ord-1;i>=0;i--){
        int u=order_buf[i]; sz[u]=1; heavy[u]=0; int best=0;
        for(int e=head[u];e;e=nxt[e]){
            int v=to_[e];
            if(v!=par[u]){sz[u]+=sz[v];if(sz[v]>best){best=sz[v];heavy[u]=v;}}
        }
    }
}

void dfs_hld() {
    static int sn[MAXN], sh[MAXN];
    int top=0; sn[top]=1; sh[top]=1; top++; timer_hld=0;
    while(top>0){
        top--;
        int u=sn[top], h=sh[top];
        head_chain[u]=h; pos_[u]=++timer_hld; node_at[timer_hld]=u;
        for(int e=head[u];e;e=nxt[e]){
            int v=to_[e];
            if(v!=par[u]&&v!=heavy[u]){sn[top]=v;sh[top]=v;top++;}
        }
        if(heavy[u]){sn[top]=heavy[u];sh[top]=h;top++;}
    }
}

// Iterative segment tree (1-indexed, size n)
// Stores min values
// Size: next power of 2 >= n
int seg_n;
long long seg[4*MAXN]; // use 2*seg_n space

void seg_build() {
    seg_n=1; while(seg_n<n) seg_n<<=1;
    for(int i=0;i<2*seg_n;i++) seg[i]=LLONG_MAX;
    for(int i=1;i<=n;i++) seg[seg_n+i-1]=a[node_at[i]];
    for(int i=seg_n-1;i>=1;i--) seg[i]=min(seg[2*i],seg[2*i+1]);
}

void seg_update(int i, long long v) { // i is 1-indexed HLD pos
    i+=seg_n-1; seg[i]=v;
    for(i>>=1;i>=1;i>>=1) seg[i]=min(seg[2*i],seg[2*i+1]);
}

long long seg_query_min(int l, int r) { // [l,r] 1-indexed
    long long res=LLONG_MAX;
    for(l+=seg_n-1,r+=seg_n; l<r; l>>=1,r>>=1){
        if(l&1) res=min(res,seg[l++]);
        if(r&1) res=min(res,seg[--r]);
    }
    return res;
}

// Find leftmost pos in [l,r] (1-indexed) with val == target
// We need recursive-style descent on iterative segtree
// Actually implement recursive but with the flat array
int seg_first(int node, int nl, int nr, int l, int r, long long target) {
    if(l>nr||r<nl||seg[node]>target) return -1;
    if(nl==nr) return nl;
    int m=(nl+nr)>>1;
    int res=seg_first(2*node,nl,m,l,r,target);
    if(res!=-1) return res;
    return seg_first(2*node+1,m+1,nr,l,r,target);
}

int seg_last(int node, int nl, int nr, int l, int r, long long target) {
    if(l>nr||r<nl||seg[node]>target) return -1;
    if(nl==nr) return nl;
    int m=(nl+nr)>>1;
    int res=seg_last(2*node+1,m+1,nr,l,r,target);
    if(res!=-1) return res;
    return seg_last(2*node,nl,m,l,r,target);
}

// Wrappers using seg_n as tree size (1-indexed positions 1..n)
inline int qFirst(int l, int r, long long target) { return seg_first(1,1,seg_n,l,r,target); }
inline int qLast(int l, int r, long long target)  { return seg_last(1,1,seg_n,l,r,target); }

// Path decomposition
struct Seg { int l,r; bool rev; };
static Seg top_segs[40], bot_segs[40], path_segs[80];
static int path_seg_cnt;

void decomposePath(int u, int v) {
    int tc=0, bc=0;
    while(head_chain[u]!=head_chain[v]){
        if(dep[head_chain[u]]<dep[head_chain[v]]){
            bot_segs[bc++]={pos_[head_chain[v]],pos_[v],false};
            v=par[head_chain[v]];
        } else {
            top_segs[tc++]={pos_[head_chain[u]],pos_[u],true};
            u=par[head_chain[u]];
        }
    }
    if(dep[u]>dep[v]) top_segs[tc++]={pos_[v],pos_[u],true};
    else               bot_segs[bc++]={pos_[u],pos_[v],false};
    path_seg_cnt=0;
    for(int i=0;i<tc;i++) path_segs[path_seg_cnt++]=top_segs[i];
    for(int i=bc-1;i>=0;i--) path_segs[path_seg_cnt++]=bot_segs[i];
}

int findFirst(long long target) {
    for(int i=0;i<path_seg_cnt;i++){
        auto& s=path_segs[i];
        int res=s.rev?qLast(s.l,s.r,target):qFirst(s.l,s.r,target);
        if(res!=-1) return res;
    }
    return -1;
}

int distToPos(int hld_pos) {
    int count=0;
    for(int i=0;i<path_seg_cnt;i++){
        auto& s=path_segs[i];
        if(s.rev){
            if(hld_pos>=s.l&&hld_pos<=s.r) return count+s.r-hld_pos+1;
            count+=s.r-s.l+1;
        } else {
            if(hld_pos>=s.l&&hld_pos<=s.r) return count+hld_pos-s.l+1;
            count+=s.r-s.l+1;
        }
    }
    return count;
}

long long pathMin(int u, int v) {
    long long res=LLONG_MAX;
    while(head_chain[u]!=head_chain[v]){
        if(dep[head_chain[u]]<dep[head_chain[v]]) swap(u,v);
        res=min(res,seg_query_min(pos_[head_chain[u]],pos_[u]));
        u=par[head_chain[u]];
    }
    if(dep[u]>dep[v]) swap(u,v);
    res=min(res,seg_query_min(pos_[u],pos_[v]));
    return res;
}

long long solve(int x, int y) {
    long long m=pathMin(x,y);
    int u=x,v=y;
    while(head_chain[u]!=head_chain[v]){
        if(dep[head_chain[u]]<dep[head_chain[v]]) swap(u,v);
        u=par[head_chain[u]];
    }
    int lca_dep=dep[(dep[u]<dep[v])?u:v];
    long long L=dep[x]+dep[y]-2*lca_dep+1;
    long long full=m*L;
    int sn=((m&1)==0)?x:y, en=((m&1)==0)?y:x;
    decomposePath(sn,en);
    int hp=findFirst(m);
    if(hp==-1) return full;
    return full+distToPos(hp)-1;
}

int main() {
    n=IO::ri();
    for(int i=1;i<=n;i++) a[i]=IO::ri();
    for(int i=0;i<n-1;i++){int u=IO::ri(),v=IO::ri();addEdge(u,v);}
    dfs_size(); dfs_hld(); seg_build();
    q=IO::ri();
    while(q--){
        int op=IO::ri();
        if(op==1){int p=IO::ri();long long v=IO::ri();a[p]=v;seg_update(pos_[p],v);}
        else{int x=IO::ri(),y=IO::ri();IO::wi(solve(x,y));}
    }
    IO::flush();
}