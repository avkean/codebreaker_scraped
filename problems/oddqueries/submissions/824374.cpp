#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 2e5+5;
struct FenwickTree {
  vector<ll> ft;
  FenwickTree(ll m) {ft.resize(m+1);}
  ll rsq(ll j) {
      ll sum = 0;
      for (; j; j-=j&-j) sum += ft[j];
      return sum;
  }
  void update(ll i,ll v) {for (;i < ft.size(); i += (i&-i)) ft[i] += v;}
};
FenwickTree FT(maxn);

ll N,Q,a[maxn];
ll sm = 0;

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> Q;
    for(int i=1;i<=N;i++) cin >> a[i];
    for(int i=1;i<=N;i++){
        sm += a[i];
        FT.update(i,a[i]);
    }

    while(Q--){
        ll l,r,k;cin >> l >> r >> k;
        ll cur = sm;
        cur -= FT.rsq(r)-FT.rsq(l-1);
        cur += (r-l+1)*k;
        cout << (cur&1 ? "YES":"NO") << '\n';
    }
}