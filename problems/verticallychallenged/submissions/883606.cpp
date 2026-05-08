#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
using vll = vector<ll>;
using tll = tuple<ll, ll, ll>;
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i))
#define INF LLONG_MAX/4
#define MOD 998244353LL
void updateBIT(ll n, ll x, ll val, vll& BIT){
	for (; x <= n; x += (x & -x)) BIT[x] += val;
}

ll getsum(ll x, vll& BIT){
	ll res = 0;
	for(; x >= 1; x -= x & -x) res += BIT[x];
	return res;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n, k; cin >> n >> k;
    vector<ll> BIT(n+1, 0);
    vector<ll> v(n+1);
    REP(i, 1, n) cin >> v[i];
    ll firstans = n;
    REP(i, 1, k) {
        updateBIT(n, v[i], 1LL, BIT);
        firstans = min(v[i], firstans);
    }
    cout << firstans << endl;
    ll cnt = k;
    while(cnt < n){
        cnt++; 
        updateBIT(n, v[cnt], 1LL, BIT);
        ll l = 1, r = n, ans = n;
        while(l <= r){
                ll mid = (l+r)/2;
                if (getsum(n, BIT) - getsum(mid-1, BIT) >= k){
                        ans = mid;
                        l = mid + 1;
                }
                else r = mid - 1;
        }
        cout << ans << '\n';
    }
}