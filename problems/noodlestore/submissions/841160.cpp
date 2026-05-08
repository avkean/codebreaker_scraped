#include <bits/stdc++.h>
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
#define ti tuple<ll,ll,ll,ll>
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
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 5e5+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}


int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    unordered_map<int, int> order;
    unordered_map<int, int> time;
    unordered_map<int, int> runout;
    queue<int> q;

    int T;
    cin >> T;
    for (int t = 1; t <= T; t++) {
        int a; cin >> a;
        if (a == 1) {
            int c, lt, f;
            cin >> c >> lt >> f;
            time[c] = lt;
            order[c] = f;
            q.push(c);
        } else if (a == 2) {
            int c, f;
            cin >> c >> f;
            order[c] = f;
        } else if (a == 3) {
            int f; 
            cin >> f;
            runout[f] = 1;
        } else {
            while (!q.empty()) {
                if (runout[order[q.front()]]) {
                    q.pop();
                    continue;
                }
                if (t > time[q.front()]) {
                    q.pop();
                    continue;
                }
                break;
            }
            if (!q.empty()) {
                cout << q.front() << nl;
                q.pop();
            } else {
                cout << -1 << nl;
            }
        }
    }



}
/*

*/