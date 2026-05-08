#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 5e5+5;
const ll max2n = maxn*2;
struct FenwickTree {
  vector<ll> ft;
  FenwickTree(ll m) {ft.resize(m+1);}
  ll rsq(ll j) {
      ll sum = 0;
      for (; j; j-=j&-j) sum += ft[j];
      return sum;
  }
  ll qry(ll i,ll j){
    return rsq(j)-rsq(i-1);
  }
  void upd(ll i,ll v) {for (;i < ft.size(); i += (i&-i)) ft[i] += v;}
  ll select(ll k){
      ll p = 1ll<<ll(log2(ft.size()));
      ll i=0;
      while(p){
          if(k > ft[i+p]){
              k -= ft[i+p];
              i += p;
          }
          p >>= 1;
      }
      return i+1;
  }
};
FenwickTree FT(maxn),FT1(max2n),FTcnt(max2n),FTpos(max2n),FT2(max2n);

ll N,Q,upd=0,a[maxn];
vector<array<ll,3>> quer;
ll st[maxn],tar[maxn];
vector<ll> st2[maxn];
vector<pair<ll,ll>> ord;

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=1;i<=N;i++) cin >> a[i];
    cin >> Q;
    while(Q--){
        ll cmd;cin >> cmd;
        if(cmd==1) upd++;
        else if(cmd==2){
            ll l,r;cin >> l >> r;
            quer.push_back({l,r,upd});
        }
    }


    for(int i=1;i<=N;i++) ord.push_back({a[i],i});
    sort(ord.begin(),ord.end());
    for(int i=N;i>0;i--){
        ll f = ord.back().second;
        ll t = i;
        ord.pop_back();
        st[f] = FT.rsq(f);
        tar[f] = t;
        st2[st[f]].push_back(f);
        FT.upd(f,1);
    }
    for(int i=1;i<=N;i++) FT1.upd(i,a[i]);

    for(int i=0,cur=0;i<quer.size();i++){
        while(cur<min(quer[i][2],N)){
            for(ll jump:st2[cur]){
                FT1.upd(jump,-a[jump]);
                FTcnt.upd(jump,1);
                FTpos.upd(tar[jump],1);
                FT2.upd(tar[jump],a[jump]);
            }
            cur++;
            FTcnt.upd(cur,-1);//all jumper move left
            FTcnt.upd(N+cur,1);//N unaffected as jumper stuck there
        }
        ll l = quer[i][0];
        ll r = quer[i][1];
        l += cur;
        r += cur;
        ll ans = 0;
        ans += FT1.qry(l,r);

        ll xth = FTcnt.rsq(l-1)+1;
        ll yth = FTcnt.rsq(r);
        //jumpers arranged in order of their destination
        ans += FT2.qry(FTpos.select(xth),FTpos.select(yth));
        cout << ans << '\n';
    }
}