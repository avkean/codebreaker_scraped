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
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 5e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int q;
	cin >> q;

	auto op1 = [](ld a, ld b) {
		ld r = (a + b) / 2.0;
		r = llround(r * 10.0) / 10.0;
		cout << fixed << setprecision(1) << r << nl;
	};

	auto op2 = [](ld a, ld b) {
		ld r = sqrtl(a * a + b * b);
		r = llround(r * 100.0) / 100.0;
		cout << fixed << setprecision(2) << r << nl;
	};

	auto op3 = [](ld a, ld b) {
		ld d = b * b - 4.0 * a * (a - b);
		if (d < 0) {
			cout << "No solution!" << nl;
		} else {
			ld s = sqrtl(d);
			ld r = max((-b + s) / (2.0 * a), (-b - s) / (2.0 * a));
			r = llround(r * 100.0) / 100.0;
			cout << fixed << setprecision(2) << r << nl;
		}
	};

	while (q--) {
		ld a, b;
		char op;
		cin >> a >> op >> b;
		if (op == '$') op1(a, b);
		else if (op == '|') op2(a, b);
		else if (op == '?') op3(a, b);
	}

}
/*

*/