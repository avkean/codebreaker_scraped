// #pragma GC optimize("03,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 200007
#define inf LLONG_MAX/20
#define pi pair<int, int>
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
#define mod 1000000007
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

struct node{
	node *l = nullptr, *r = nullptr;
	int s, e, m;
	int val, lazy;
	node(int _s, int _e){
		s = _s;
		e = _e;
		
		m = (s+e)/2;
		lazy = 0;
		val = 0;
        if (s != e) {
            l = new node(s, m);
            r = new node(m + 1, e);
        }
	}
	void create(){
		if (s != e){
			if (l == nullptr){
				l = new node(s, m);
				r = new node(m+1, e);
			}
		}
	}
	void prop(){
		if (lazy == 0) return;
		val += lazy;
		
		if (s != e){
			l->lazy += lazy;
			r->lazy += lazy;
		}
		
		lazy = 0;
	}
	int query(int qs, int qe){
		prop();
		if (qs <= s && e <= qe){
			return val;
		}
		
		if (qe <= m){
			return l->query(qs, qe);
		}
		if (qs > m){
			return r->query(qs, qe);
		}
		return min(l->query(qs, m), r->query(m+1, qe));
	}
	void update(int qs, int qe, int k){
		prop();
		if (qs <= s && e <= qe){
			//completely covered
			lazy += k;
			prop();
			return;
		}
		
		if (qe <= m){
			l->update(qs, qe, k);
		}
		else if (qs > m){
			r->update(qs, qe, k);
		}
		else{
			l->update(qs, m, k);
			r->update(m+1, qe, k);
		}
		l->prop(); r->prop();
		val = min(l->val, r->val);
	}
};

int r, c, k;
vector<pi> mischief;

int compress(int& val, vector<int>& values) {
    return lower_bound(values.begin(), values.end(), val) - values.begin();
}

bool check(int mid) {
    vector<int> px, py;
    vector<int> comx, comy;
    map<int, vector<pair<int, pi>>> intx, inty;
    px.push_back(0);
    px.push_back(r - 1);
    py.push_back(0);
    py.push_back(c - 1);
    comx.push_back(0);
    comx.push_back(r - 1);
    comy.push_back(0);
    comy.push_back(c - 1);
    for (auto [x, y]: mischief) {
        int x1 = max(0ll, x - mid);
        int x2 = min(r - 1, x + mid);
        int y1 = max(0ll, y - mid);
        int y2 = min(c - 1, y + mid);
        comx.push_back(x1);
        comx.push_back(x2);
        if (x2 + 1 < r) comx.push_back(x2 + 1);
        if (x1 > 0) comx.push_back(x1 - 1);
        comy.push_back(y1);
        comy.push_back(y2);
        if (y2 + 1 < c) comy.push_back(y2 + 1);
        if (y1 > 0) comy.push_back(y1 - 1);
        intx[x1].push_back(mp(1, mp(y1, y2)));
        intx[x2 + 1].push_back(mp(0, mp(y1, y2)));
        inty[y1].push_back(mp(1, mp(x1, x2)));
        inty[y2 + 1].push_back(mp(0, mp(x1, x2))); 
        if (x1 > 0) px.push_back(x1 - 1);
        px.push_back(x1);
        px.push_back(x2 + 1);
        if (y1 > 0) py.push_back(y1 - 1);
        py.push_back(y1);
        py.push_back(y2 + 1);
    }
    sort(px.begin(), px.end());
    px.erase(unique(px.begin(), px.end()), px.end());
    sort(comx.begin(), comx.end());
    comx.erase(unique(comx.begin(), comx.end()), comx.end());
    sort(py.begin(), py.end());
    py.erase(unique(py.begin(), py.end()), py.end());
    sort(comy.begin(), comy.end());
    comy.erase(unique(comy.begin(), comy.end()), comy.end());
    int maxx = 0, maxy = 0, minx = r - 1, miny = c - 1;
    node for_x(0, comy.size() - 1);
    for (auto x : px) {
        if (x >= r) break;
        for (auto [cse, se] : intx[x]) {
            auto [s, e] = se;
            s = compress(s, comy);
            e = compress(e, comy);
            if (cse == 1) {
                for_x.update(s, e, 1);
            } else if (cse == 0) {
                for_x.update(s, e, -1);
            }
        }
        if (for_x.query(0, comy.size() - 1) == 0) {
            minx = min(minx, x);
            maxx = max(maxx, x);
        }
    }
    node for_y(0, comx.size() - 1);
    for (auto y : py) {
        if (y >= c) break;
        for (auto [cse, se] : inty[y]) {
            auto [s, e] = se;
            s = compress(s, comx);
            e = compress(e, comx);
            if (cse) {
                for_y.update(s, e, 1);
            } else {
                for_y.update(s, e, -1);
            }
        }
        if (for_y.query(0, comx.size() - 1) == 0) {
            miny = min(miny, y);
            maxy = max(maxy, y);
        }
    }
    int horizontal = ceil((maxx - minx + ((maxx - minx) % 2 == 0)) / 2);
    int vertical = ceil((maxy - miny + ((maxy - miny) % 2 == 0)) / 2);
    if (maxx - minx > 2LL * mid || maxy - miny > 2LL * mid) return false;
    return true;
}

void solve() {
    cin >> r >> c >> k;
    for (int i = 0, a, b; i < k; i++) {
        cin >> a >> b;
        a--;
        b--;
        mischief.push_back(mp(a, b));
    }
    int l = 0, r = 1e9 + 7;
    int ans = inf;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    cout << ans;
}


int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    input2();
    return 0;
}