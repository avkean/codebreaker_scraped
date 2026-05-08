#include <bits/stdc++.h>
using namespace std;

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
#define vi vector<int>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
//ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e6+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

    int n, k;
    cin >> n >> k;

    map<int, pii> mp;
    vector<int> c(n), d(n);
    rep(i, 0, n) {
        cin >> c[i];
    }
    rep(i, 0, n) {
        cin >> d[i];

        if (mp.count(d[i])) {
            auto [cj, j] = mp[d[i]];
            if (c[i] < c[j]) {
                mp[d[i]] = {c[i], i};
            }
        } else {
            mp[d[i]] = {c[i], i};
        }
    }

    priority_queue<array<int, 3>> pq;
    for (auto [di, p] : mp) {
        auto [ci, i] = p;

        if (sz(pq) < k) {
            pq.push({ci, di, i});
            continue;
        }

        if (ci < pq.top()[0]) {
            pq.pop();
            pq.push({ci, di, i});
        }
    }

    if(sz(pq) < k) {
        cout << -1;
        return 0;
    }

    ll sum = 0;
    vector<pii> ans;
    while (!pq.empty()) {
        auto [ci, di, i] = pq.top();
        pq.pop();
        ans.emplace_back(di, i);
        sum += ci;
    }

    cout << sum << nl;

    sort(all(ans));
    for (auto [di, i] : ans) {
        cout << i + 1 << " ";
    }

}

/*

*/