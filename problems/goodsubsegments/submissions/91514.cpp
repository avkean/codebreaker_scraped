#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pi;
#define f first
#define s second
#define FAST ios_base::sync_with_stdio(0); cin.tie(0);
#define all(x) x.begin(),x.end()
typedef pair<int, pi> pii;
 
const int maxn =  500010;
const int INF = LLONG_MAX/2;
const int mod = 1e9+7;

int n;
int A[maxn], rans[maxn];
int Q;
vector <pi> queries[maxn];

struct node {
	int s,m,e, v=1, cnt, timev = 0;
	int lazy = 0, ans = 0;
	node *l, *r;
	node (int _s, int _e) {
		s = _s; e = _e;
		m = (s + e) / 2;
		if (s != e) {
			l = new node(s, m);
			r = new node(m+1,e);
			cnt = l -> cnt + r -> cnt;
		} else {
			cnt = 1;
		}
	}
	
	//The lowest at node [1,n] will always be 0 ([r,r])
	//timev != 0 signifies that there is some v=0 in this node.
	//As we push down to lower nodes, we just have to locate which side the 0 is on.
	//Cnt will be the same if we are pushing over the entire node. 
	//It only changes if we are updating specific sides.
	void push() {
		if (lazy != 0) {
			v += lazy;
			if (s != e) {
				l -> lazy += lazy;
				r -> lazy += lazy;
			}
			lazy = 0;
		}
		
		if (timev != 0) {
			ans += timev * cnt;
			if (s != e) {
				if (l -> v + l -> lazy <= r -> v + r -> lazy) l -> timev += timev;
				if (r -> v + r -> lazy <= l -> v + l -> lazy) r -> timev += timev;
			}
			timev = 0;
		}
	}
	
	void upd(int x, int y, int nv) {
		push();
		if (x == s and e == y) lazy += nv;
		else {
			if (x > m) r -> upd(x,y,nv);
			else if (y <= m) l -> upd(x,y,nv);
			else l -> upd(x,m,nv), r -> upd(m+1,y,nv);
			l -> push(); r -> push();
			v = min(l -> v, r -> v);
			cnt = 0;
			
			if (l -> v == v) cnt += l -> cnt;
			if (r -> v == v) cnt += r -> cnt;
		}
	}
	
	int query(int x, int y) {
		push();
		if (s == x and e == y) return ans;
		else if (x > m) return r -> query(x,y);
		else if (y <= m) return l -> query(x,y);
		else return l -> query(x,m) + r -> query(m+1,y);
	}
	
} *root;

int32_t main() {
	FAST
	cin >> n;
	for (int i = 1;i<=n;i++) cin >> A[i];
	cin >> Q; 
	for (int i =0;i<Q;i++) {
		int l,r; cin >> l >> r;
		queries[r].push_back(pi(l, i));
	}
	
	root = new node(1,n);
	stack <pi> minstack, maxstack;
	
	minstack.push(pi(-INF, 0));
	maxstack.push(pi(INF, 0));
	
	for (int r = 1; r <= n; r++) {
		int x = A[r];
		while (minstack.top().f > x) {
			auto [vv, prev] = minstack.top(); minstack.pop();
			root -> upd(minstack.top().s + 1, prev, vv);
		}
		root -> upd(minstack.top().s + 1, r, -x);
		minstack.push(pi(x, r));
		
		while (maxstack.top().f < x) {
			auto [vv, prev] = maxstack.top(); maxstack.pop();
			root -> upd(maxstack.top().s + 1, prev, -vv);
		}
		root -> upd(maxstack.top().s + 1, r, x);
		maxstack.push(pi(x, r));
		
		root -> upd(1, r, -1);		
		root -> timev += 1;
		
		for (auto [l, indx] : queries[r]) {
			rans[indx] = root -> query(l, r);
		}
	}
	for (int i =0;i<Q;i++) cout << rans[i] << "\n";
}
