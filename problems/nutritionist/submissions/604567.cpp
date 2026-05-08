#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 200005;
struct ds{
    ll  sum;
	ll k;
    set<pair<ll,ll>> _in,_out;
    ds(ll k): sum(0), k(k){}
    void add(pair<ll,ll> x){
        _in.insert(x);
        sum += x.first;
        if(_in.size()>k){
            set<pair<ll,ll>>::iterator itr = _in.begin();
            sum -= itr->first;
            _out.insert(*itr);
            _in.erase(itr);
        }
    }
    void del(pair<ll,ll> x){
        set<pair<ll,ll>>::iterator itr = _out.find(x);
        if(itr!=_out.end()){
            _out.erase(itr);
            return;
        }
        itr = _in.find(x);
        sum -= x.first;
        _in.erase(itr);
        if(_in.size()<k && !_out.empty()){
            itr = (--_out.end());
            sum += itr->first;
            _in.insert(*itr);
            _out.erase(itr);
        }
    }
};

ll N,K,L;
pair<ll,ll> guy[maxn];
int main(){
    scanf("%lld%lld%lld",&N,&K,&L);
    for(int i=1;i<=N;i++) scanf("%lld%lld",&guy[i].first,&guy[i].second);

    ds money(K);
    sort(guy+1,guy+N+1);
    ll ans = 0;
    for(ll l=1,r=1;r<=N;r++){
        money.add({guy[r].second,r});
        for(;guy[r].first-guy[l].first>L;l++){
            money.del({guy[l].second,l});
        }
        ans = max(ans,money.sum);
    } 
    printf("%lld\n",ans);
}