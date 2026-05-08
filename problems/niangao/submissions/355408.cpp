#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

struct node{
	int s, e, m, val;
	node *l, *r;
	node(int _s, int _e){
		s = _s, e = _e, m = (s + e) >> 1;
		val = 1e18;
		l = r = nullptr;
	}
	void mc(){
		if(l != nullptr || s == e)return;
		l = new node(s, m);
		r = new node(m+1, e);
	}
	void upd(int p, int v){
		if(s == e)val = v;
		else {
			mc();
			if(p <= m)l->upd(p, v);
			else r->upd(p, v);
			val = min(l->val, r->val);
		}
	}
	
	int qry(int a, int b){
		if(a == s && b == e)return val;
		if(l == nullptr)return 1e18;
		else if(b <= m)return l->qry(a, b);
		else if(a > m)return r->qry(a, b);
		else return min(l->qry(a, m), r->qry(m+1, b));
	}
}*root;

void solve(){
	set <pi> s;
	s.insert({1, 1e15});
	root = new node(1, 1e15);
	int n; cin >> n;
	map <int, set <int> > mp;
	mp[(int)1e15].insert(1);
	root->upd(1e15, 1);
	while(n--){
		int a, b; cin >> a >> b;
		auto it = s.upper_bound({a, 1e16});
		if(it != s.begin()){
			it--;
			pi tmp = *it;
			//cerr << tmp.fi << ' ' << tmp.se << '\n';
			if(tmp.se >= a + b - 1){
				cout << a << ' ' << a + b - 1 << '\n';
				pi lf = {tmp.fi, a - 1};
				s.erase(tmp);
				pi rg = {a + b, tmp.se};
				mp[tmp.se - tmp.fi + 1].erase(tmp.fi);
				root->upd(tmp.se - tmp.fi + 1, 1e18);
				if(!mp[tmp.se - tmp.fi + 1].empty()){
					root->upd(tmp.se - tmp.fi + 1, *mp[tmp.se - tmp.fi + 1].begin());
				}
				if(lf.se >= lf.fi){
					s.insert(lf);
					mp[lf.se - lf.fi + 1].insert(lf.fi);
					root->upd(lf.se - lf.fi + 1, *mp[lf.se - lf.fi + 1].begin());
				}
				if(rg.se >= rg.fi){
					s.insert(rg);
					mp[rg.se - rg.fi + 1].insert(rg.fi);
					root->upd(rg.se - rg.fi + 1, *mp[rg.se - rg.fi + 1].begin());
				}
				continue;
			}
		}
		int x = root->qry(b, 1e15);
		//cerr << x << '\n';
		cout << x << ' ' << x + b - 1 << '\n';
		it = s.upper_bound({x, 1e16});
		if(it != s.begin()){
			it--;
			pi tmp = *it;
			if(tmp.se >= x + b - 1){
				pi lf = {tmp.fi, x - 1};
				s.erase(tmp);
				pi rg = {x + b, tmp.se};
				mp[tmp.se - tmp.fi + 1].erase(tmp.fi);
				root->upd(tmp.se - tmp.fi + 1, 1e18);
				if(!mp[tmp.se - tmp.fi + 1].empty()){
					root->upd(tmp.se - tmp.fi + 1, *mp[tmp.se - tmp.fi + 1].begin());
				}
				if(lf.se >= lf.fi){
					s.insert(lf);
					mp[lf.se - lf.fi + 1].insert(lf.fi);
					root->upd(lf.se - lf.fi + 1, *mp[lf.se - lf.fi + 1].begin());
				}
				if(rg.se >= rg.fi){
					s.insert(rg);
					mp[rg.se - rg.fi + 1].insert(rg.fi);
					root->upd(rg.se - rg.fi + 1, *mp[rg.se - rg.fi + 1].begin());
				}
				continue;
			}
			else assert(0);
		}
		else assert(0);
	}
}

main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int tc = 1;
	//cin >> tc;
	for(int tc1=1;tc1<=tc;tc1++){
		// cout << "Case #" << tc1 << ": ";
		solve();
	}
}
