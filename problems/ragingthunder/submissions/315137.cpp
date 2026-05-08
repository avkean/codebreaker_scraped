#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;
string str;
struct vals {
	int s, e, lfgap, rtgap, gapdist, lfsnk, rtsnk, snkdist; 
	bool lend, rend; // '<' is true, '>' is false
};
struct node {
	int s, e, m; vals v; bool lazy;
	node* l, * r;
	node(int _s, int _e){
		s = _s, e = _e, m = (s + e) >> 1; lazy = 0;
		if (s == e) v = {s, e, -1, -1, 1, -1, -1, 1, str[s] == '<', str[s] == '<'};
		else{
			l = new node(s, m);
			r = new node(m + 1, e);
			v = merge(l->v, r->v);
		}
	}
	vals merge(vals a, vals b) {
		vals res;
		// s and e
		res.s = a.s; res.e = b.e;
		// lfgap
		if (a.lfgap != -1) res.lfgap = a.lfgap;
		else if (a.rend && !b.lend) res.lfgap = a.e;
		else res.lfgap = b.lfgap;
		// rtgap
		if (b.rtgap != -1) res.rtgap = b.rtgap;
		else if (a.rend && !b.lend) res.rtgap = a.e;
		else res.rtgap = a.rtgap;
		// gapdist
		res.gapdist = max(a.gapdist, b.gapdist);
		if (a.rend && !b.lend){
			res.gapdist = max(res.gapdist, a.e - (a.rtgap == -1 ? a.s - 1 : a.rtgap));
			res.gapdist = max(res.gapdist, (b.lfgap == -1 ? b.e : b.lfgap) - a.e);
		}
		else res.gapdist = max(res.gapdist, (b.lfgap == -1 ? b.e : b.lfgap) - (a.rtgap == -1 ? a.s - 1 : a.rtgap));
		// lfsnk
		if (a.lfsnk != -1) res.lfsnk = a.lfsnk;
		else if (!a.rend && b.lend) res.lfsnk = a.e;
		else res.lfsnk = b.lfsnk;
		// rtsnk
		if (b.rtsnk != -1) res.rtsnk = b.rtsnk;
		else if (!a.rend && b.lend) res.rtsnk = a.e;
		else res.rtsnk = a.rtsnk;
		// snkdist
		res.snkdist = max(a.snkdist, b.snkdist);
		if (!a.rend && b.lend){
			res.snkdist = max(res.snkdist, a.e - (a.rtsnk == -1 ? a.s - 1 : a.rtsnk));
			res.snkdist = max(res.snkdist, (b.lfsnk == -1 ? b.e : b.lfsnk) - a.e);
		}
		else res.snkdist = max(res.snkdist, (b.lfsnk == -1 ? b.e : b.lfsnk) - (a.rtsnk == -1 ? a.s - 1 : a.rtsnk));
		// lend and rend
		res.lend = a.lend;
		res.rend = b.rend;
		return res;
	}
	void flip(){
		swap(v.lfgap, v.lfsnk);
		swap(v.rtgap, v.rtsnk);
		swap(v.gapdist, v.snkdist);
		v.lend = !v.lend; v.rend = !v.rend;
		lazy = !lazy;
	}
	void propo(){
		if (!lazy) return;
		l->flip();
		r->flip();
		lazy = 0;
	}
	void update(int x, int y){
		if (x == s && y == e){
			flip();
			return;
		}
		propo();
		if (y <= m) l->update(x, y);
		else if (x > m) r->update(x, y);
		else {
			l->update(x, m);
			r->update(m + 1, y);
		}
		v = merge(l->v, r->v);
	}
	vals query(int x, int y){
		if (x == s && y == e) return v;
		propo();
		if (y <= m) return l->query(x, y);
		else if (x > m) return r->query(x, y);
		else return merge(l->query(x, m), r->query(m + 1, y));
	}
};
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0); cout.tie(0);
	int nums, queries; cin >> nums >> queries;
	cin >> str;
	node *root = new node(0, nums - 1);
	for (int i = 0; i < queries; i++) {
		int l, r; cin >> l >> r;
		l--; r--;
		root->update(l, r);
		cout << root->query(l, r).gapdist << '\n';
	}
	return 0;
}