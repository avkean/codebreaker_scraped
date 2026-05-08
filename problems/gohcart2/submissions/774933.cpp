#include <bits/stdc++.h>

#pragma GCC optimize("O3")

using namespace std;

using ll = long long;

#define int ll

using ii = pair<int, int>;
using iii = tuple<int, int, int>;

constexpr int INF = 1e18 + 5;
constexpr int MAXN = 500'000 + 5;

string carts;

struct Node {
	Node *l, *r;
	int s, e, m;
	int pref0, pref1, suff0, suff1, contig0, contig1;
	bool lazy = false;
	
	void merge_nodes(Node *a, Node *b) {
		if (a->pref0 == a->e - a->s + 1) {
			pref0 = a->pref0 + b->pref0;
		}
		else pref0 = a->pref0;
		
		if (b->suff0 == b->e - b->s + 1) {
			suff0 = a->suff0 + b->suff0;
		}
		else suff0 = b->suff0;
	
		contig0 = max({a->contig0, b->contig0, a->suff0 + b->pref0});
	
		if (a->pref1 == a->e - a->s + 1) {
			pref1 = a->pref1 + b->pref1;
		}
		else pref1 = a->pref1;
		
		if (b->suff1 == b->e - b->s + 1) {
			suff1 = a->suff1 + b->suff1;
		}
		else suff1 = b->suff1;
	
		contig1 = max({a->contig1, b->contig1, a->suff1 + b->pref1});
	}
	
	Node(int a, int b) {
		s = a; e = b; m = (s + e) / 2;
		if (s == e) {
			bool is1 = carts[s-1] == '1'; 
			if (is1) {
				pref0 = suff0 = contig0 = 0;
				pref1 = suff1 = contig1 = 1;
			}
			else {
				pref0 = suff0 = contig0 = 1;
				pref1 = suff1 = contig1 = 0;
			}
		}
		else {
			l = new Node(s, m);
			r = new Node(m+1, e);
			
			merge_nodes(l, r);
		}
	}
	
	void flip() {
		swap(pref0, pref1);
		swap(suff0, suff1);
		swap(contig0, contig1);
		lazy ^= 1;
	}
	
	void prop() {
		if (!lazy) return;
		
		l->flip();
		r->flip();
		
		lazy = false;
	}
	
	void range_flip(int a, int b) {
		if (e < a || b < s) return;
		
		if (a <= s && e <= b) {
			flip(); return;
		}
		
		prop();
		l->range_flip(a, b);
		r->range_flip(a, b);
		merge_nodes(l, r);
	}
	
	// max contig, prefix, suffix
	iii range_query(int a, int b) {
		if (a <= s && e <= b) {
			return iii{contig1, pref1, suff1};
		}
		
		prop();
		
		if (b <= m) {
			return l->range_query(a, b);
		}
		else if (a > m) {
			return r->range_query(a, b);
		}
		else {
			iii q1 = l->range_query(a, b);
			iii q2 = r->range_query(a, b);
			
			int ans0 = max({get<0>(q1), get<0>(q2), get<2>(q1) + get<1>(q2)});
			int ans1;
			
			if (get<1>(q1) == m - max(s, a) + 1) {
				ans1 = get<1>(q1) + get<1>(q2);
			}
			else ans1 = get<1>(q1);
			
			int ans2;
			
			if (get<2>(q2) == min(e, b) - (m+1) + 1) {
				ans2 = get<2>(q2) + get<2>(q1);
			}
			else ans2 = get<2>(q2);
			
			return iii{ans0, ans1, ans2};
		}
	}
	
	void print_nodes() {
		cout << s << ' ' << e << " pref0 " << pref0 << " pref1 " << pref1 << " suff0 " << suff0 << " suff1 " << suff1 << " contig0 " << contig0 << " contig1 " << contig1 << '\n';
	
		if (s == e) return;
		
		l->print_nodes();
		r->print_nodes();
	}
};

signed main() {
	ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);

	int N, Q; cin >> N >> Q;
	cin >> carts;
	
	Node *node = new Node(1, N);
	
	//node->print_nodes();
	while (Q--) {
		int a, b, c; cin >> a >> b >> c;
		if (a == 1) {
			node->range_flip(b, c);
		}
		else {
			cout << get<0>(node->range_query(b, c)) << '\n';
		}
	}
}
