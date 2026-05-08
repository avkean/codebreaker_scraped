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
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n, k; cin >> n >> k;
    vector<ll> v(n);
    REP(i, 0, n-1){
        cin >> v[i];
    }
    ll minsum = 1e16;
    ll l = 0;
    ll sum = 0;
    REP(r, 0, n-1){
        sum += v[r];
        while(sum >= k){
                minsum = min(minsum, sum);
                sum -= v[l];
                l++;
        }
    }
    cout << minsum;
}