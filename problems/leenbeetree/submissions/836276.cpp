#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <set>
#include <string>
#include <queue>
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

const int MAXN=1e5+5;
vector<int> adj[MAXN];
int pots[MAXN];
int path[MAXN];
int numpots[MAXN];

int leaves(int node, int par) {
  if ((SZ(adj[node])==1&&adj[node][0]==par)||(SZ(adj[node])==0)) {
    path[node]=1;
    return 1;
  }
  int sum=0;
  for (int c: adj[node]) {
    if (c==par) continue;
    sum+=leaves(c,node);
  }
  path[node]=sum;
  return sum;
}

int potions(int node, int par) {
  int sum = 0;
  for (int c:adj[node]) {
    if (c==par) continue;
    sum+=potions(c, node);
  }
  sum+=numpots[node];
  return min(sum, path[node]);
}

signed main(){
  FAST;
  int n; cin>>n;
  FOR(i,n) cin>>pots[i];
  FOR(i,n-1){
    int a,b; cin>>a>>b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }
  memset(path,0,sizeof(path));
  int leaf=leaves(1,-1);

  memset(numpots,0,sizeof(numpots));
  FOR(i,leaf) numpots[pots[i]]++;

  cout<<potions(1,-1);
  return 0;
}