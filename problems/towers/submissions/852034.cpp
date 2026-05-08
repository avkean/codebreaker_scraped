#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>
#define mp make_pair

#define fir first
#define sec second

const int inf = 1e18; 
const int MAX = 1e6;

bool DEBUG = 1;

struct node {
	node *l, *r;
	int s, e, m;
	
	int mx = -inf;
	
	node(int s_, int e_) : s(s_), e(e_) {
		if(s == e) return;
		
		m = (s + e) / 2;
		l = new node(s, m);
		r = new node(m + 1, e); 
		
		return;
	}
	
	void combine() {
		mx = max(l -> mx, r -> mx); 
		return; 
	}
	
	void upd(int p, int v) {
		if(s == e && s == p) {
			mx = v;
			return;
		}
		
		if(p <= m) l -> upd(p, v);
		else r -> upd(p, v);
		
		combine();
		return;
	}
	
	int qry(int left, int right) {
		if(left > e || right < s) return -inf;
		if(left <= s && right >= e) return mx;
		
		return max(l -> qry(left, right), r -> qry(left, right)); 
	}
};


int32_t main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	int n, d;
	cin >> n >> d;
	
	int arr[n];
	for(int i = 0; i < n; i++) cin >> arr[i];
	
	int ord[n];
	for(int i = 0; i < n; i++) ord[i] = arr[i];
	sort(ord, ord + n);
	
	pi con[n];
	for(int i = 0; i < n; i++) con[i] = mp(arr[i], i);
	sort(con, con + n);
	
	int dp[n];
	dp[0] = 1;
	
	int a = lower_bound(ord, ord + n, arr[0]) - ord; 
	
	node seg(0, n - 1);
	seg.upd(a, dp[0]); 
	
	for(int i = 1; i < n; i++) {
		int lb = upper_bound(ord, ord + n, arr[i] - d) - ord - 1;
		int ub = lower_bound(ord, ord + n, arr[i] + d) - ord; 
		
		int prev = max(seg.qry(0, lb), seg.qry(ub, n - 1)); 
		dp[i] = prev + 1; 
		
		int pos = lower_bound(ord, ord + n, arr[i]) - ord; 
		seg.upd(pos, dp[i]);
	}
	
	cout << seg.qry(0, n - 1) << '\n';
	
	deque<int> ans;
	
	int cur = seg.qry(0, n - 1);
	int prev = inf;
	 
	for(int i = n - 1; i >= 0; i--) {
		if(dp[i] != cur) continue;
		
		if(abs(prev - arr[i]) >= d) {
			ans.push_front(i); 
			prev = arr[i]; 
			
			cur--; 
		} 
	}
	
	for(auto it : ans) cout << it + 1 << ' '; 
}


/*


*/
