#include <bits/stdc++.h>
using namespace std;
const int MAXA = 1e5 + 5;
struct node {
	int s, e, m, v, lazy;
	node *l, *r;
	node(int _s, int _e): s(_s), e(_e), m((_s+_e)>>1), v(-3*(s+1)), lazy(0), l(NULL) {}
	void create() {
		if(s == e || l)
			return;
		l = new node(s, m);
		r = new node(m+1, e);
	}
	void prop() {
		if(s == e)
			return;
		l->lazy += lazy;
		l->v += lazy;
		r->lazy += lazy;
		r->v += lazy;
		lazy = 0;
	}
	void up(int x, int y, int u) {
		if(s == x && e == y) {
			v += u;
			lazy += u;
			return;
		}
		create();
		if(y <= m)
			l->up(x,y,u);
		else if(x>m)
			r->up(x,y,u);
		else {
			l->up(x,m,u);
			r->up(m+1,y,u);
		}
		v = max(l->v, r->v) + lazy;
	}
	int bsta() {
		if(s == e)
			return (v >= 0 ? s : -1);
		create();
		prop();
		if(r->v >= 0)
			return r->bsta();
		return l->bsta();
	}
};
const int SQUIRT = 300;
struct sqrtable {
	vector<int> lazy;
	vector<vector<int>> inc, stor;
	int n, b;
	sqrtable(int _n): n(_n), b((_n+SQUIRT-1)/SQUIRT) {
		lazy.resize(b);
		inc.resize(b);
		stor.resize(b);
	}
	int comp() {
		int ans = 0;
		for(int i=0;i<b;i++) {
			if(inc[i].size())
				ans += inc[i].end()-lower_bound(inc[i].begin(),inc[i].end(),-lazy[i]);
			else {
				int cnt = lazy[i] - 3 * (i * SQUIRT + 1);
				if(cnt >= 0)
					cnt = cnt / 3 + 1;
				cnt = max(cnt, 0);
				cnt = min(cnt, min(n-i*SQUIRT,SQUIRT));
				ans += cnt;
			}
		}
		return ans;
	}
	void up(int x, int v) {
		int y = x / SQUIRT;
		int sz = min(n-y*SQUIRT,SQUIRT);
		if(!stor[y].size()) {
			stor[y].resize(sz);
			for(int i=0;i<sz;i++)
				stor[y][i] = -3 * (i + (y * SQUIRT) + 1);
		}
		inc[y].resize(sz);
		for(int i=0;i<sz;i++) {
			if(i >= x - y * SQUIRT)
				stor[y][i] += v;
			inc[y][i] = stor[y][i];
		}
		sort(inc[y].begin(), inc[y].end());
		for(int i=y+1;i<b;i++)
			lazy[i] += v;
	}
};
int main() {
    int K, N, Q;
	cin >> K >> N >> Q;
	if(K == 1) {
		priority_queue<pair<int,int>> pq;
		int A[N];
		node *pref[MAXA];
		for(int i=0;i<MAXA;i++)
			pref[i] = new node(0,N-1);
		for(int i=0;i<N;i++) {
			cin >> A[i];
			pref[A[i]]->up(i,N-1,4);
		}
		for(int i=0;i<MAXA;i++)
			pq.push({pref[i]->bsta(),i});
		for(int P,S;Q--;) {
			cin >> P >> S;
			P--;
			pref[A[P]]->up(P,N-1,-4);
			pq.push({pref[A[P]]->bsta(),A[P]});
			pref[A[P]=S]->up(P,N-1,4);
			pq.push({pref[A[P]]->bsta(),A[P]});
			while(1) {
				auto [len, no] = pq.top();
				if(len == pref[no]->bsta()) {
					cout << len + 1 << "\n";
					break;
				} else
					pq.pop();
			}
		}
	} else {
		int A[N], ans = 0;
		sqrtable* st[MAXA];
		for(int i=0;i<MAXA;i++)
			st[i] = new sqrtable(N);
		for(int i=0;i<N;i++) {
			cin >> A[i];
			st[A[i]]->up(i, 4);
		}
		for(int i=0;i<MAXA;i++)
			ans += st[i]->comp();
		for(int P,S;Q--;) {
			cin >> P >> S;
			P--;
			ans -= st[A[P]]->comp();
			st[A[P]]->up(P,-4);
			ans += st[A[P]]->comp();
			ans -= st[A[P]=S]->comp();
			st[A[P]]->up(P,4);
			ans += st[A[P]=S]->comp();
			cout << ans << "\n";
		}
	}
}