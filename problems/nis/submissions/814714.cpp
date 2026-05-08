#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i)) 
void update(ll n, ll x, ll v, vector<ll>& BIT){
    for(; x <= n; x += x & -x) BIT[x] += v;
}
ll get(ll x, vector<ll>& BIT){
    ll res = 0;
    for(; x >= 1; x -= x & -x) res += BIT[x];
    return res;
}
ll compress(ll val, vector<ll>& vals){
	auto it = lower_bound(vals.begin(), vals.end(), val);
	return it - vals.begin() + 1;
}
const ll MOD = 1e9 + 7;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n; cin >> n;
    vector<ll> v(n+1);
    vector<ll> vals;
    REP(i, 1, n){
	cin >> v[i];
	vals.push_back(v[i]);
    }
    sort(vals.begin(), vals.end());
	vals.erase(unique(vals.begin(),vals.end()),vals.end());
    vector<ll> BIT(n+1, 0);
    ll cnt = 0;
    REP(i, 1, n){
	ll vi_compressed = compress(v[i], vals);
	ll numseq = (get(vi_compressed - 1, BIT) + 1) % MOD;
	cnt += numseq;
	update(n, vi_compressed, numseq, BIT);
    }
    cout << cnt % MOD;
}