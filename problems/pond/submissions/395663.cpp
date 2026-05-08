#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef vector<int> vint;

int read() {
	int a = 0, b = 0; char c = getchar();
	while (c < '0' || c > '9') b ^= (c == '-'), c = getchar();
	while (c >= '0' && c <= '9') a = a * 10 - 48 + c, c = getchar();
	return b ? -a : a;
}
typedef long double ld;
const int N = 300005;
const ll inf = 4.5e18;
int n, m;
ll x[N], s[N];

struct pot { ll x, y; };
pot operator + (pot a, pot b) { return {a.x + b.x, a.y + b.y}; }
pot operator - (pot a, pot b) { return {a.x - b.x, a.y - b.y}; }
pot operator - (pot a) { return {-a.x, -a.y}; }
ld fk(pot c) { return ld(c.y) / c.x; }

ll sol() {
	static ll f[N], g[N];
	memset(f, 0x3f, sizeof f);
	f[m] = 0;
	auto cll = [&](int k) { return f[k] - s[k] * (k - 1); };
	auto clr = [&](int k) { return f[k] + s[k] * (n - k); };
	typedef deque<pot> dpot;
	dpot L{{m, cll(m)}}, R{{m, clr(m)}};
	auto ins = [&](dpot &a, ll x, ll y) {
		pot p = {x, y};
		if (x < a[0].x) {
			while (a.size() > 1 && fk(a[0] - p) >= fk(a[1] - p)) a.pop_front();
			a.push_front(p);
		} else {
			while (a.size() > 1 && fk(a[a.size() - 1] - p) <= fk(a[a.size() - 2] - p)) a.pop_back();
			a.push_back(p);
		}
	};
	auto calc = [&](dpot &a, ll k) {
		int l = 0, r = a.size() - 1;
		ll ans = inf;
		while (l <= r) {
			int m = (l + r) / 2;
			ans = min(ans, a[m].y - a[m].x * k);
			if (m + 1 < a.size() && fk(a[m] - a[m + 1]) < k) l = m + 1;
			else r = m - 1;
		}
		return ans;
	};
	int l = m - 1, r = m + 1;
	while (l + n - r + 1) {
		//cerr << "B " << l << ' ' << r << endl;
		if (!l) f[r] = calc(L, -s[r]) - s[r], ++r;
		else if (r == n + 1) f[l] = calc(R, -s[l]) - s[l] * n, --l;
		else {
			f[r] = calc(L, -s[r]) - s[r];
			f[l] = calc(R, -s[l]) - s[l] * n;
			//cerr << "C " << l << ' ' << r << ' ' << f[l] << ' ' << f[r] << endl;
			if (f[l] < f[r]) {
				ins(L, l, cll(l));
				--l;
			} else {
				ins(R, r, clr(r));
				++r;
			}
		}
	}
	//for (int i = 1; i <= n; ++i) cerr << f[i] << ' '; cerr << endl;
	
	assert(f[1] == f[n]);
	return min(f[1], f[n]) * 2;
}

int main() {
	n = read(), m = read(); for (int i = 2; i <= n; ++i) x[i] = read();
	for (int i = 2; i <= n; ++i) s[i] = s[i - 1] + x[i];
	cerr << "A" << endl;
	ll ans = sol();
	for (int i = 1; i <= n; ++i) ans += abs(s[i] - s[m]);
	cout << ans << '\n';
	return 0;
}