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
    ll q; cin >> q;
    map<ll, ll> mp;
    while(q--){
        ll x, y; cin >> x >> y;
        if (x == 1){
                mp[y] += 1;
        }
        else if (x == 2){
                mp[y] -= 1;
                if (mp[y] == 0){
                        mp.erase(y);
                }
        }
        else if (x == 3){
                auto it = mp.lower_bound(y);
                if (it != mp.end()) cout << it->first << endl;
                else cout << "-1" << endl;
        }
    }
}