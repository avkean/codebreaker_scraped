#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 3e5+5;
struct UFDS{
  vector<ll> p,sz;
  UFDS(ll m){
      p.resize(m);
      iota(p.begin(),p.end(),0);
  }
  ll find(ll i){return (p[i] == i ? i : p[i] = find(p[i]));}
  void unify(ll i,ll j){
      i = find(i);
      j = find(j);
      if(i == j) return;
      p[i] = j;
  }
};
UFDS l(maxn),r(maxn);

ll N,Q,clr[maxn];
ll ans[maxn];
int main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> Q;
    for(int i=1;i<=N;i++) clr[i] = i;
    fill(ans+1,ans+N+1,1);
    
    while(Q--){
        ll cmd;cin >> cmd;
        if(cmd==1){
            ll x,c;cin >> x >> c;
            ll lb = l.find(x);
            ll ub = r.find(x);
            ans[clr[lb]] -= ub-lb+1;
            ans[c] += ub-lb+1;
            clr[lb] = c;
            if(clr[lb-1]==clr[lb]){
                l.unify(lb,lb-1);
                r.unify(lb-1,lb);
            }
            clr[ub] = c;
            if(clr[ub]==clr[ub+1]){
                l.unify(ub+1,ub);
                r.unify(ub,ub+1);
            }
        }
        else{
            ll x;cin >> x;
            cout << ans[x] << '\n';
        }
    }
}