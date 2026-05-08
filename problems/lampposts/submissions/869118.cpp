#include <bits/stdc++.h>
#include "lampposts.h"
using namespace std;

template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (int i = 0; i < v.size(); ++i) os << v[i] << (i == v.size() - 1 ? "" : ", ");
    return os << "]";
}
void dbg_out() { cerr << endl; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)

typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

void find_lampposts(int l, int n, int x[]) {
    vector<int> t(n, -1);

    int id = nearest_lamppost(l);

    function<void(int, int, int, int)> f = [&](int a, int b, int i, int j) {
        if (i == j) return;
        if (b == a + 1) {
            t[j] = b;
            return;
        }

        int mid = (a + b) / 2;
        int k = nearest_lamppost(mid);

        f(a, mid, i, k);
        f(mid, b, k, j);
    };

    f(0, l, 0, id);

    x[0] = 0;
    for (int i = 1; i < n; i++) {
        x[i] = 2 * (t[i] - 1) - x[i - 1];
    }
}