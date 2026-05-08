#include <bits/stdc++.h>
using namespace std;
#define int LL
typedef long long LL;
typedef double D;
typedef vector<int> VI;
typedef set<int> SI;
typedef map<int, int> MII;
typedef pair<int, int> PII;
 
#define A first
#define B second
#define SZ(x) int(x.size())
#define PB push_back
#define FR(i, a, b) for (int i = (a); i < (b); i++)
#define FOR(i, n) FR(i, 0, n)
#define RF(i, a, b) for (int i = (a); i >= (b); i--)
#define FRA(a, x) for (auto a: (x))
#define endl '\n'
 
template <typename T> inline void set_min(T &a, T b) {if(b < a) a = b;}
template <typename T> inline void set_max(T &a, T b) {if(b > a) a = b;}
 
int n, k;
const int MXN = 400005;
int arr[MXN];

struct segmin {
	
	int seg[MXN * 4];
	multiset<int> av[MXN];
	
	segmin() {
		// cout << "A" << endl;
		FOR(i, MXN*4) {
			seg[i] = INT_MAX;
		}
		// cout << "!HEre" << endl;
	}
	
	void add(int i, int v) {
		add(1, 0, 2 * n, i + n, v);
	}
	
	void rem(int i, int v) {
		rem(1, 0, 2 * n, i + n, v);
	}
	
	int qry(int l, int r) {
		return qry(1, 0, 2 * n, n + l, n + r);
	}
	
	void add(int ind, int l, int r, int p, int v) {
		if (l == r) {
			av[p].insert(v);
			seg[ind] = *av[p].begin();
			return;
		}
		int m = (l + r) / 2;
		if (p <= m) add(ind*2, l, m, p, v);
		else add(ind*2+1, m+1, r, p, v);
		seg[ind] = min(seg[ind*2], seg[ind*2+1]);
	}
	
	void rem(int ind, int l, int r, int p, int v) {
		if (l == r) {
			av[p].erase(av[p].find(v));
			seg[ind] = av[p].empty() ? INT_MAX : *av[p].begin();
			return;
		}
		int m = (l + r) / 2;
		if (p <= m) rem(ind*2, l, m, p, v);
		else rem(ind*2+1, m+1, r, p, v);
		seg[ind] = min(seg[ind*2], seg[ind*2+1]);
	}
	
	int qry(int ind, int l, int r, int ql, int qr) {
		if (ql <= l && r <= qr) {
			return seg[ind];
		}
		if (ql > r || qr < l) {
			return INT_MAX;
		}
		int m = (l + r) / 2;
		return min(
			qry(ind*2, l, m, ql, qr),
			qry(ind*2+1, m+1, r, ql, qr)
		);
	}
	
};

struct Qry {
	
	vector<pair<PII, int>> pres;
	
	void add(int a, int b, int idx) {
		pres.PB({{a, b}, idx});
	}
	
	
	
	int solve() {
		int ans = 0;
		FRA(x, pres) {
			FRA(y, pres) {
				if (x.A.A <= y.A.A && y.A.A <= x.A.A + k) {
					if (x.A.B <= y.A.B && y.A.B <= x.A.B + k) {
						set_max(ans, y.B - x.B);
					}
				}
			}
		}
		
		
		
		
		return ans;
	}
	
	segmin avl;
	multiset<PII> available;
	
	int tget(int l, int r) {
		// cout << "HEr!e" << endl;
		int v = avl.qry(l, r);
		// cout << "HE!!re" << endl;
		return v;
		/*
		int mn = INT_MAX;
		FRA(x, available) {
			if (l <= x.A && x.A <= r) set_min(mn, x.B);
		}
		return mn;
		*/
	}
	
	
	
	void rem_available(int y, int idx) {
		// available.erase(available.find(make_pair(y, idx)));
		// cout << "HEre" << endl;
		avl.rem(y, idx);
		// cout << "HEre!" << endl;
	}
	
	void add_available(int y, int idx) {
		// available.insert({y, idx});
		// cout << "HEre!!" << endl;
		avl.add(y, idx);
		// cout << "HEre!!!" << endl;
	}
	
	int solvefast() {
		// x, y, id
		vector<tuple<int, int, int>> ins, dels;
		FRA(oi, pres) {
			auto [x, y] = oi.first;
			int id = oi.second;
			// insert
			ins.PB(make_tuple(x, y, id));
			// delete
			dels.PB(make_tuple(x+k, y, id));
		}
		sort(ins.begin(), ins.end());
		sort(dels.begin(), dels.end());
		
		int res = 0;
		
		int didx = 0;
		
		FRA(iev, ins) {
			auto [x, y, idx] = iev;
			while (didx < dels.size() && get<0>(dels[didx]) < x) {
				auto [dx, dy, del_idx] = dels[didx];
				rem_available(dy, del_idx);
				didx++;
			}
			
			add_available(y, idx);
			
			set_max(res, idx - tget(y - k, y));
			
		}
		
		return res;
		
	}
	
};
 
void solve() {
	
	cin >> n >> k;
	FOR(i, n) {
		cin >> arr[i+1];
	}
	
	int ans = 0;
	
	for (int mn=1; mn<=3; mn++) {
		
		// cout << "with min " << mn << endl;
	
		int o1 = 1, o2 = 2; // 1, 2
		if (mn == 1) o1 = 3; // 3, 2
		else if (mn == 2) o2 = 3; // 1, 3
		
		vector<PII> rt = {{0, 0}};
		for (int i=1; i<=n; i++) {
			auto pb = rt.back();
			if (arr[i] == mn) {
				pb.first--;
				pb.second--;
			}
			else if (arr[i] == o1) {
				pb.first++;
			}
			else {
				pb.second++;
			}
			rt.PB(pb);
		}
		
		// cout << "A!!!" << endl;
		Qry q;
		// cout << "!A!!!" << endl;
		
		FOR(i, n+1) {
			q.add(rt[i].A, rt[i].B, i);
		}
		
		// cout << "3A!!!" << endl;
		set_max(ans, q.solvefast());
		
		// cout << "A3!!!" << endl;
		
	}
	
	cout << ans << endl;
	
}
 
signed main() {
	ios_base::sync_with_stdio(false); cin.tie(NULL); cout.tie(NULL);
	
	int t = 1;
	// cin >> t;
	while (t--) solve();
	
}