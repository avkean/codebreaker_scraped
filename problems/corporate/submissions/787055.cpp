#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 3e5+5;

struct SparseTable{
  ll n,logn;
  vector<ll> arr;
  vector<vector<ll>> table;
  SparseTable(vector<ll> tmp){
    arr = tmp;
    n = tmp.size();
    logn = 65-__builtin_clzll(n);
    table.resize(logn+1);
    for(ll i=0;i<=logn;i++) table[i].resize(n);
    for(ll i=0;i<n;i++) table[0][i] = i;
    for(ll i=1;(1ll<<i)<=n;i++){
      for(ll j=0;j+(1ll<<i)-1<n;j++){
        ll x = table[i-1][j];
        ll y = table[i-1][j+(1<<(i-1))];
        table[i][j] = (arr[x] >= arr[y] ? x:y);
      }
    }
  }
  ll RMQ(ll i,ll j){
    ll k = 63-__builtin_clzll(j-i+1);
    ll x = table[k][i];
    ll y = table[k][j-(1<<k)+1];
    return (arr[x] >= arr[y] ? x:y);
  }
}* table;

ll N,K;
vector<ll> p;
ll pre[maxn];
unordered_map<ll,ll> mp[maxn];
ll ans = 0;

void dnc(ll l,ll r){
  if(l>r) return;
  ll mid = table->RMQ(l,r);
  dnc(l,mid-1);
  dnc(mid+1,r);
  if(l==r){
    mp[mid][pre[l]%K]++;
    return;
  }

  ll left,right;
  if(l<=mid-1) left = table->RMQ(l,mid-1);
  else left = mid;
  if(mid+1<=r) right = table->RMQ(mid+1,r);
  else right = mid;
  assert(left!=mid || right!=mid);

  if(mp[right].size()<mp[left].size()){
    mp[left][pre[mid-1]%K]--;
    mp[left][pre[l-1]%K]++;
    ll cur = (pre[mid]-p[mid])%K;
    cur = (cur+K)%K;
    if(mp[left].count(cur)) ans += mp[left][cur];

    mp[left][pre[mid-1]%K]++;
    for(pair<ll,ll> itr:mp[right]){
        ll cur = (itr.first-p[mid])%K;
        cur = (cur+K)%K;
        if(mp[left].count(cur)) ans += mp[left][cur]*itr.second;
    }
    mp[right][pre[mid]%K]++;
    if(--mp[left][pre[l-1]%K]==0) mp[left].erase(pre[l-1]%K);
  }
  else{
    if(mp[right].count((pre[mid-1]+p[mid])%K)) ans += mp[right][(pre[mid-1]+p[mid])%K];
    mp[right][pre[mid]%K]++;
    mp[left][pre[mid-1]%K]--;
    mp[left][pre[l-1]%K]++;
    for(pair<ll,ll> itr:mp[left]){
        if(mp[right].count((itr.first+p[mid])%K)) ans += mp[right][(itr.first+p[mid])%K]*itr.second;
    }
    if(--mp[left][pre[l-1]%K]==0) mp[left].erase(pre[l-1]%K);
    if(++mp[left][pre[mid-1]%K]==0) mp[left].erase(pre[mid-1]%K);
  }

  if(mp[left].size()>mp[right].size()) swap(mp[left],mp[right]);
  for(pair<ll,ll> itr:mp[left]) mp[right][itr.first] += itr.second;
  swap(mp[mid],mp[right]);
}

int main(){
	scanf("%lld%lld",&N,&K);
	p.resize(N+1);for(int i=1;i<=N;i++) scanf("%lld",&p[i]);

  for(int i=1;i<=N;i++) pre[i] = p[i]+pre[i-1];
	table = new SparseTable(p);
  dnc(1,N);

  printf("%lld\n",ans);
}