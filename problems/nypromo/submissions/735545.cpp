//orz pan
//no way am I seeing the dnc without edi

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e5+5;

ll N,T,m[maxn];
struct DS{
    multiset<ll,less<ll>> _in;
    multiset<ll,greater<ll>>_out;
    ll l,r,sum,sz;
    DS(){
        l = 0;
        r = 0;
        sz = 0;
        sum = 0;
    }

    void add(ll x){
        ++sz;
        sum += x;
        _in.insert(x);
        equi();
    }
    void rem(ll x){
        --sz;
        if(!_in.empty() && *_in.begin() <= x){
            sum -= x;
            assert(_in.find(x)!=_in.end());
            _in.erase(_in.find(x));
        }
        else{
            _out.erase(_out.find(x));
        }
        equi();
    }
    void equi(){
        while(2*T-sz < ll(_in.size()) && !_in.empty()){
            _out.insert(*_in.begin());
            sum -= *_in.begin();
            _in.erase(_in.begin());
        }
        while(2*T-sz > ll(_in.size()) && !_out.empty()){
            _in.insert(*_out.begin());
            sum += *_out.begin();
            _out.erase(_out.begin());
        }
    }

    void set(ll _l,ll _r){
        for(;_l < l;l--) add(m[l-1]);
        for(;r < _r;r++) add(m[r+1]);
        for(;l < _l;l++) rem(m[l]);
        for(;_r < r;r--) rem(m[r]);
    }
};
DS ds;
ll dp[maxn];

void dnc(ll l,ll r,ll optl,ll optr){
    if(l>r) return;

    ll mid = l+r>>1;
    ll opt = -1;

    dp[mid] = -1;
    for(ll k=optl;k<=min(mid,optr);k++){
        ds.set(k,mid);
        if(ds.sum >= dp[mid]){
            dp[mid] = ds.sum;
            opt = k;
        }
    }

    dnc(l,mid-1,optl,opt);
    dnc(mid+1,r,opt,optr);
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> T;
    for(int i=0;i<N;i++) cin >> m[i];
    ds.add(m[0]);

    dnc(0,N-1,0,N-1);
    cout << *max_element(dp,dp+N) << '\n';
}