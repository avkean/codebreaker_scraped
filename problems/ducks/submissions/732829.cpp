#include "ducks.h"
#include <bits/stdc++.h>
#define int long long 
#define debug(x) if(0)cout << #x << " is " << x << endl;
#define dbg(x)if(0) if(dist == funny) cout << #x << " is " << x << endl;
#define gg(x) if(0) if(fun) cout << #x << " is " << x << endl;
using namespace std;
const int INF = 1e18;
int funny = -1;
int fun = 0;
struct duck{
  int x, p;
  duck(int X=0, int P=0){
    x = X;
    p = P;
  }
};
bool cmp(duck A, duck B){
  return A.x > B.x;
}
vector<duck> ducks;
multiset<pair<int, int>> pos;
struct dat{
  int dec, quot, rem, idx;
  dat(int x=0, int mod=1, int id=0){
    dec = mod;
    
    rem = (x % mod + mod) % mod;
    quot = (x-rem) / mod;
    idx = id;
  }
};
void add(dat &x, dat y){
  int v = x.quot * x.dec + x.rem + y.quot * y.dec + y.rem;
  int nmod = x.dec + y.dec;
  x = dat(v, nmod, x.idx);
}
void sub(dat &x, int v){
  int guy = x.quot * x.dec + x.rem - v;
  int mod = x.dec;
  x = dat(guy, mod, x.idx);
}
dat mn(dat x, dat y){
  if(x.quot < y.quot) return x;
  else return y;
}
struct node{
  int S, E, M, ladd;
  node *l, *r;
  dat V;
  node(int s, int e){
    S = s;
    E = e;
    M = (S + E) >> 1;
    ladd = 0;
    V = dat(0, 1, s);
    if(s == e) return;
    l = new node(S, M);
    r = new node(M+1, E);
  }
  void prop(){
    if(S == E) return;
    if(ladd != 0){
      l->V.quot += ladd;
      r->V.quot += ladd;
      l->ladd += ladd;
      r->ladd += ladd;
      ladd = 0;
    }
  }
  void pt_sub(int x, int val){
    prop();
    if(S == E){
      sub(V, val);
      return;
    }
    if(x <= M) l->pt_sub(x, val);
    else r->pt_sub(x, val);
    V = mn(l->V, r->V);
  }
  void pt_upd(int x, dat val){
    prop();
    if(S == E){
      V = val;
      return;
    }
    if(x <= M) l->pt_upd(x, val);
    else r->pt_upd(x, val);
    V = mn(l->V, r->V);
    
  }
  dat pt_query(int x){
    prop();
    if(S == E){
      return V;
    }
    if(x <= M) return l->pt_query(x);
    else return r->pt_query(x);
  }
  void range_dec(int s, int e){
    if(s > e) return;
    prop();
    if(s == S && e == E){
      V.quot -= 1;
      ladd -= 1;
      return;
    }
    if(e <= M){
      l->range_dec(s, e);
    }
    else if(s > M){
      r->range_dec(s, e);
      
    }
    else{
      l->range_dec(s, M);
      r->range_dec(M+1, e);
    }
    V = mn(l->V, r->V);
  }
}*seggs;
vector<int> t;
vector<int> y;
int N, M;
dat inf;
bool chain(multiset<pair<int, int>>::iterator it, int curX){
  int idx = (*it).second;
  assert(idx < M);
  gg(idx)
  gg((*it).first)
  if((*it).first < curX) return false;
  dat guy = seggs->pt_query(idx);
  if(guy.quot < 0){
    auto it2 = it;
    it2--;
    int idx2 = (*it2).second;
    if((*it2).first < curX) return false;
    dat guy2 = seggs->pt_query(idx2);
    gg(guy.quot)
    add(guy2, guy);
    gg(guy.quot)
    seggs->pt_upd(idx2, guy2);
    seggs->pt_upd(idx, inf);
    pos.erase({y[idx], idx});
    gg("nxt")
    
    return chain(pos.find({y[idx2], idx2}), curX);
  }
  else return true;
}
bool chk(int dist){
  if(dist == funny) fun = 1;
  else fun = 1;
  seggs = new node(0, M+5);
  pos.clear();
  for(int i=0;i<M;i++) pos.insert({y[i], i});
  pos.insert({-1, -1});
  y.push_back(INF);
  for(int i=0;i<M;i++){
    seggs->pt_upd(i, dat(t[i], y[i+1]-y[i], i));
  }
  for(duck d:ducks){
    gg(d.x)
    if(d.p >= dist) continue;
    auto it = pos.upper_bound({d.x + d.p, INF});
    it--;
    gg("gi")
    if((*it).first < d.x) return false;
    auto it2 = pos.upper_bound({d.x + dist, -INF});
    it2--;
    int idx = (*it).second;
    if(it == it2){
      seggs->pt_sub(idx, dist - d.p); 
      gg(idx)
      gg(seggs->pt_query(idx).quot)
      if(!chain(it, d.x)) return false;
    }
    else{
      gg("hear ye")
      auto it3 = it;
      it3++;
      int chng = (*it3).first - d.x - d.p;
      int eidx = (*it2).second;
      seggs->pt_sub(idx, chng);
      if(!chain(it, d.x)) return false;
      seggs->range_dec(idx+1, eidx-1);
      while(seggs->V.quot < 0){
        gg(seggs->V.quot)
        gg("boom!")
        gg(seggs->pt_query(seggs->V.idx).quot)
        gg(seggs->V.idx)
        if(!chain(pos.find({y[seggs->V.idx], seggs->V.idx}), d.x)) return false;
      }
      chng = d.x + dist - y[eidx];
      seggs->pt_sub(eidx, chng);
      dbg("big boom")
      if(!chain(pos.find({y[eidx], eidx}), d.x)) return false;
      
    }
    
    
  }
  return true;
}
long long max_movement(int32_t n, int32_t m, std::vector<int32_t> x, std::vector<int32_t> p, std::vector<int32_t> Y, std::vector<int32_t> T) {
  N = n;
  M = m;
  for(int i=0;i<N;i++) ducks.push_back(duck(x[i], p[i]));
  sort(ducks.begin(), ducks.end(), cmp);
  vector<pair<int, int>> guys;
  for(int i=0;i<M;i++) guys.push_back({Y[i], i});
  sort(guys.begin(), guys.end());
  for(int i=0;i<M;i++){
    t.push_back(T[guys[i].second]);
    y.push_back(Y[guys[i].second]);
  }
  inf.quot = INF;
  inf.dec = 1;
  int l = 0;
  int r = INF;
  while(r > l){
    int m = (l + r + 1) >> 1;
    if(chk(m)) l = m;
    else r = m - 1;
  }
  return l;
}  
