#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>
#define mp make_pair

#define fir first
#define sec second

bool DEBUG = 1;

const int inf = 1e18; 
const int MAX = 1e6 + 3;

int arr[MAX];

struct node {
	node *l, *r;
	int s, e, m;
	int val = 0, lazy = 0; 
	
	node(int s_, int e_) : s(s_), e(e_) {
		if(s == e) {
			
			return;
		}
		
		m = (s + e) / 2;
		l = new node(s, m);
		r = new node(m + 1, e); 
		
		return; 
	}
	
	void prop() {
		if(!lazy) return; 
		
		l -> val += lazy;
		l -> lazy += lazy;
		r -> val += lazy; 
		r -> lazy += lazy; 
		
		lazy = 0; 
	}
	
	void upd(int left, int right, int v) {
		if(left > e || right < s) return;
		if(left <= s && right >= e) {
			val += v;
			lazy += v;
			
			return; 
		}
		
		prop();
		l -> upd(left, right, v);
		r -> upd(left, right, v);
		
		val = max(l -> val, r -> val); 
	}
	
	int qry(int left, int right) {
		if(left > e || right < s) return 0;
		if(left <= s && right >= e) return val;
		
		prop();
		return max(l -> qry(left, right), r -> qry(left, right)); 
	}
};

struct query {
	int r, k, idx; 
};

int32_t main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

	int n, m;
	cin >> n >> m;
	
	for(int i = 1; i <= n; i++) cin >> arr[i];
	
	vector<query> q[n + 1];
	for(int i = 0; i < m; i++) {
		int l, r, k;
		cin >> l >> r >> k;
		
		q[l].push_back({r, k, i}); 
	}
	
	deque<int> dq; 
	
	arr[n + 1] = inf; 
	dq.push_back(n + 1); 
	
	node seg(1, n); 
	
	int ans[m]; 
	for(int l = n; l > 0; l--) {
		while(1) {
			int cur = dq.back();
			if(arr[cur] >= arr[l]) break;
			
			//arr[l] is bigger, so the other arr is redundant to keep.
			//remove the sum of previous element and add the sum of previous element to iself (since it is now the second biggest)
			dq.pop_back();
			seg.upd(cur, cur, arr[cur]);
			seg.upd(cur + 1, dq.back() - 1, -arr[cur]); 
		}
		
		//insert influence of this element. 
		seg.upd(l + 1, dq.back() - 1, arr[l]);
		dq.push_back(l); 
		
		for(query it : q[l]) {
			ans[it.idx] = (seg.qry(l, it.r) <= it.k); 
		}
	}
	
	for(auto it : ans) cout << it << '\n'; 
}

/*


*/
