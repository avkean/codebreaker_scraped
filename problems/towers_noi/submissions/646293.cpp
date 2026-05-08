#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <limits.h>
#include <set>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <deque>
#include <map>
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
typedef long long LL;
typedef long double LD;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

const int MAXN=1e6+6;
int ans[MAXN];
map<PII, int> id;

signed main(){
  FAST;
  int n; cin>>n;

  set<int> x[MAXN];
  FOR(i,n){
    int a,b; cin>>a>>b;
    id[{a,b}]=i;
    x[a].insert(b);
  }

  set<int> row[MAXN];
  PII pick[MAXN];
  FOR(i,MAXN){
    if (SZ(x[i])==0) pick[i]={0,0};
    else{
      int a=*x[i].begin();
      int b=*x[i].rbegin();

      row[a].insert(i);
      row[b].insert(i);
      pick[i]={a,b};
    }
  }

  set<int> bad;
  FOR(i,MAXN) if (SZ(row[i])>2) bad.insert(i);

  while(SZ(bad)>0){
    int a=*bad.begin();
    //cout<<a<<'\n';
    bad.erase(a);

    for(auto it: row[a]){
      if (it==*row[a].begin() || it==*row[a].rbegin()) continue;

      x[it].erase(a);
      if (SZ(x[it])==0) pick[it]={0,0};
      else{
        int b=*x[it].begin();
        int c=*x[it].rbegin();
        pick[it]={b,c};

        row[b].insert(it);
        if (SZ(row[b])==3) bad.insert(b);
        row[c].insert(it);
        if (SZ(row[c])==3) bad.insert(c);
      }
    }
    row[a]={*row[a].begin(), *row[a].rbegin()};
  }

  FOR(i,MAXN){
    int b=pick[i].A;
    int c=pick[i].B;
    if (b>0) ans[id[{i,b}]]=1;
    if (c>0) ans[id[{i,c}]]=1;
  }
  FOR(i,n) cout<<ans[i];
  return 0;
}