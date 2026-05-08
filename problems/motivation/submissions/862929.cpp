#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
using vll = vector<ll>;
#define fi first
#define se second
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i)) // returns 2^i
#define INF LLONG_MAX/4
#define LOG 22LL
#define MOD 676767676LL
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n; cin >> n;
    vector<ll> rest(n);
    vector<ll> e(n);
    ll sumrest = 0;
    REP(i, 0, n-1) {
        cin >> rest[i];
        sumrest += rest[i];
    }
    REP(i, 0, n-1) cin >> e[i];
    priority_queue<ll, vll, greater<ll>> pq;
    ll ans = 0;
    REP(i, 0, n-1){
        pq.push(rest[i]);
        if (e[i] == 1) {
                ans += pq.top();
                pq.pop();
        }
    }
    cout << sumrest - ans; 
}