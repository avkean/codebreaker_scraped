#pragma GCC optimize("Ofast,unroll-loops,inline,fast-math")
#pragma GCC target("avx,avx2,fma,sse4.2")
#include <iostream>
#include <vector>
using namespace std;
 
#define fi first
#define se second
 
//        _
//  _   _| |__
// | | | | '_ \
// | |_| | | | |
//  \__, |_| |_|
//  |___/         copyright

int n, m;
int cnt[4000000], lst[4000000];
vector<int> adj[1000001];
int x; char ch;

inline void readInt() {
    x = 0;
    ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9'){
		x = (x << 3) + (x << 1) + ch - '0';
		ch = getchar_unlocked();
	}
}
	
int queryLstIdx(const int node, const int tl, const int tr) {
	if (tl == tr) return lst[node];
	return (cnt[node<<1] < cnt[(node<<1)+1]) ? queryLstIdx((node<<1)+1, ((tl+tr)>>1)+1, tr) : queryLstIdx(node<<1, tl, (tl+tr)>>1);
}
	
pair<int,int> query(const int node, const int tl, const int tr, const int &l, const int &r) {
	if (tl > r || tr < l) return make_pair(0, 1e9);
		
	if (tl >= l && tr <= r) return make_pair(cnt[node], queryLstIdx(node, tl, tr));
	
	int tm = (tl+tr)>>1;
	
	if (tm < l) return query((node<<1)+1, tm+1, tr, l, r);
	if (tm >= r) return query((node<<1), tl, tm, l, r);
		
	pair<int,int> leftRes = query(node<<1, tl, tm, l, r);
	pair<int,int> rightRes = query((node<<1)+1, tm+1, tr, l, r);
		
	//cout << leftRes.fi << ", " << leftRes.se << "\n";
	//cout << rightRes.fi << ", " << rightRes.se << "\n";
	//cout << "\n";
		
	return (leftRes.fi >= rightRes.fi) ? leftRes : rightRes;
}
	
inline pair<int,int> query(int l, int r) { 
	if (l > r) return make_pair(0, 1e9);
	return query(1, 0, n - 1, l, r); 
}
	
void update(const int node, const int tl, const int tr, const int &idx, const int &c, const int &l) {
	if (tl == tr) { 
		cnt[node] = c;
		lst[node] = l;
		return;
	}
	if (idx <= (tl+tr)>>1) update(node<<1, tl, (tl+tr)>>1, idx, c, l);
	else update((node<<1)+1, ((tl+tr)>>1)+1, tr, idx, c, l);
	cnt[node] = max(cnt[node<<1], cnt[(node<<1)+1]);
}
	
inline void update(const int &idx, const int &c, const int &l) { update(1, 0, n - 1, idx, c, l); }

void solve() {
	readInt(); n = x;
	readInt(); m = x;
	
	for (int i = 0; i < n; i++) {
		readInt();
		adj[x].emplace_back(i);
	}
	
	//fill(cnt, cnt+4*n, 0);
	//fill(lst, lst+4*n, 1e9);
	
	int ans = 1e9, lis = 0;
	//pair<int,int> res;
	
	for (int i = m; i >= 1; i--) {
		for (const int &idx : adj[i]) {
			pair<int,int> res = query(idx+1, n-1);
			res.fi++;
		
			//cout << res.fi << ", " << res.se << "\n";
		
			if (res.fi == 1) update(idx, res.fi, idx);
			else update(idx, res.fi, res.se);
		
			if (res.fi == lis) {
				ans = min(ans, res.se-idx+1);
			}
			else if (res.fi > lis) {
				lis = res.fi;
				ans = res.se-idx+1;
			}
		}
	}
	
	cout << ans << "\n";
}	

int main() {

	//ios_base::sync_with_stdio(false);
	//cin.tie(NULL); cout.tie(NULL);
	
	solve();
	
	return 0;
}
