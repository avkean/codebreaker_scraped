#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

ll R, C, K, Q, RL, CL, RR, CR, RF, CF, W;
string S;

struct col {
	ll s, e, m, v;
	col *l, *r;

	col(ll _s, ll _e) : s(_s), e(_e), m((_s+_e)/2LL) {
		l = nullptr;
		r = nullptr;
		v = 0;
	}

	void merge() {
		v = 0;
		if (l != nullptr) {
			v += l->v;
		}
		if (r != nullptr) {
			v += r->v;
		}
	}

	void update(ll pp, ll pv) {
		//cout << "UpdateC: " << s << " " << e << endl;
		// not in range
		if (pp < s || pp > e) return;

		// singleton range
		if (s == pp && e == pp) {
			v += pv;
			return;
		}

		col* x;
		if (pp <= m) x = l;
		else x = r;

		// no node, create
		if (x == nullptr) {
			x = new col(pp, pp);
			x->update(pp, pv);
			if (pp <= m) l = x;
			else r = x;
		}
		else {
			// node within range, recurse
			if (x->s <= pp && pp <= x->e) {
				x->update(pp, pv);
			}
			else {
				// find lca of two sides
				ll cs = s, ce = e, cm;
				while (true) {
					cm = (cs + ce) / 2LL;
					if ((x->e <= cm && pp > cm) || (x->e > cm && pp <= cm)) break;
					else {
						if (pp <= cm) ce = cm;
						else cs = cm+1LL;
					}
				}
				
				// construct two new nodes
				col *c = new col(cs, ce);
				c->l = new col(pp, pp);
				c->r = x;
				if (pp > x->e) swap(c->l, c->r);

				if (x == l) l = c;
				else r = c;

				// update new nodes
				c->update(pp, pv);
			}
		}

		// merge left child and right child
		merge();
	}

	ll query(ll pa, ll pb) {
		//cout << s << " " << e << " " << v << " *2" << endl;
		ll ret = 0;
		
		// outside query range
		if (pa > e || pb < s) ret = 0;
		
		// completely within query range
		else if (pa <= s && e <= pb) ret = v;
		else {
			// recurse
			if (l != nullptr) ret += l->query(pa, pb);
			if (r != nullptr) ret += r->query(pa, pb);
		}
		//assert(ret >= 0);
		return ret;
	}

	void copy(col *px) {
		v = px->v;
		if (px->l != nullptr) {
			l = new col(px->l->s, px->l->e);;
			l->copy(px->l);
		}
		if (px->r != nullptr) {
			r = new col(px->r->s, px->r->e);
			r->copy(px->r);
		}
	}
};

struct node {
	ll s, e, m;
	node *l, *r;
	col *a;

	node(ll _s, ll _e) : s(_s), e(_e), m((_s+_e)/2) {
		l = nullptr;
		r = nullptr;
		a = new col(1, C);
	}

	void update(ll pr, ll pc, ll pv) {
		//cout << "UpdateN: " << s << " " << e << endl;
		// not in range
		if (pr < s || pr > e) return;

		// update if in range
		if (s <= pr && pr <= e) {
			a->update(pc, pv);
		}

		if (s == pr && s == e) return;

		node* x;
		if (pr <= m) x = l;
		else x = r;

		// no node, create
		if (x == nullptr) {
			x = new node(pr, pr);
			x->update(pr, pc, pv);
			if (pr <= m) l = x;
			else r = x;
		}
		else {
			// node within range, recurse
			if (x->s <= pr && pr <= x->e) {
				x->update(pr, pc, pv);
			}
			else {
				// find lca of two sides
				ll cs = s, ce = e, cm;
				while (true) {
					cm = (cs + ce) / 2;
					if ((x->e <= cm && pr > cm) || (x->e > cm && pr <= cm)) break;
					else {
						if (pr <= cm) ce = cm;
						else cs = cm+1;
					}
				}
				
				// construct two new nodes
				node *c = new node(cs, ce);
				c->a->copy(x->a);
				c->l = new node(pr, pr);
				c->r = x;
				if (pr > x->e) swap(c->l, c->r);

				// update new nodes
				if (x == l) l = c;
				else r = c;
				
				c->update(pr, pc, pv);
			}
		}
	}

	ll query(ll pa1, ll pb1, ll pa2, ll pb2) {
		//cout << s << " " << e << " *1" << endl;
		// outside query range
		if (pa1 > e || pa2 < s) return 0;
		
		ll ret = 0;
		// completely within query range
		if (pa1 <= s && e <= pa2) ret = a->query(pb1, pb2);
		else {
			// recurse
			if (l != nullptr) ret += l->query(pa1, pb1, pa2, pb2);
			if (r != nullptr) ret += r->query(pa1, pb1, pa2, pb2);
		}
		return ret;
	}
} *root1, *root2, *root1x, *root2x;

int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	cin >> R >> C >> K >> Q;

	root1 = new node(1, R);
	root2 = new node(1, R);
	root1x = new node(1, R);
	root2x = new node(1, R);

	map<pair<ll, ll>, ll> coords;

	for (ll q = 0; q < Q; q++) {
		cin >> S;
		if (S == "feed") {
			cin >> RF >> CF >> W;
			
			auto it = coords.find(make_pair(RF, CF));
			ll updv, updv2 = 0;
			if (it != coords.end()) {
				ll prevval = it->second;
				it->second = (((it->second) % K) + (W % K)) % K;
				updv = (it->second % 2) - (prevval % 2);

				if (K % 2 == 1) {
					// get update value
					if (prevval == K-1) updv2--;
					if (it->second == K-1) updv2++;
				}
			}
			else {
				updv = W % K;
				coords.insert(make_pair(make_pair(RF, CF), updv));
				if (K % 2 == 1) {
					if (updv == K-1) updv2 = 1;
					else updv2 = 0;
				}
				updv %= 2;
			}
			if (RF%2 == CF%2) {
				root1->update(RF, CF, updv);
				root1x->update(RF, CF, updv2);
			}
			else {
				root2->update(RF, CF, updv);
				root2x->update(RF, CF, updv2);
			}
		}
		else {
			cin >> RL >> CL >> RR >> CR;
			//cout << RL << " " << CL << " " << RR << " " << CR << endl;
			ll count1 = root1->query(RL, CL, RR, CR);
			ll count2 = root2->query(RL, CL, RR, CR);

			ll count1x = 0, count2x = 0; // brown cows with additional cost
			if (K % 2 == 1) {
				count1x = root1x->query(RL, CL, RR, CR);
				count2x = root2x->query(RL, CL, RR, CR);
			}
			//cout << count1 << " " << count2 << endl;
			ll req = ((RR-RL+1LL) * (CR-CL+1LL)) / 2LL;
			
			if (((RR-RL+1LL) * (CR-CL+1LL)) % 2LL == 0) {
				cout << min(req - count1 + count2 + count1x, req - count2 + count1 + count2x) << "\n";
			}
			else {
				if (RL%2 == CL%2) {
					cout << min(req+1LL - count1 + count2 + count1x, req - count2 + count1 + count2x) << "\n";
				}
				else {
					cout << min(req - count1 + count2 + count1x, req + 1LL - count2 + count1 + count2x) << "\n";
				}
			}
		}
	}
	
	return 0;
}