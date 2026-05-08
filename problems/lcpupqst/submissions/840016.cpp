#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Segtree {
    struct Node {
        ll val = 0;
        ll lazy = 0;
        bool has_lazy = false;
        Node *l = nullptr, *r = nullptr;
    };

    ll lo, hi;
    Node *root;

    Segtree(ll lo_, ll hi_) {
        lo = lo_;
        hi = hi_;
        root = nullptr;
    }

    ~Segtree() { clear(root); }

    void clear(Node *&node) {
        if (!node) return;
        clear(node->l);
        clear(node->r);
        delete node;
        node = nullptr;
    }

    void apply(Node *node, ll l, ll r, ll x) {
        node->val = x * (r - l + 1LL);
        node->lazy = x;
        node->has_lazy = true;
        clear(node->l);
        clear(node->r);
    }

    ll merge(ll a, ll b) {
        return a + b;
    }

    void push(Node *node, ll l, ll r) {
        if (!node || !node->has_lazy || l == r) return;
        ll m = (l + r) / 2;
        if (!node->l) node->l = new Node();
        if (!node->r) node->r = new Node();
        apply(node->l, l, m, node->lazy);
        apply(node->r, m + 1, r, node->lazy);
        node->has_lazy = false;
    }

    void update(Node *&node, ll l, ll r, ll L, ll R, ll x) {
        if (R < l || r < L) return;
        if (L <= l && r <= R) {
            if (x == 0) {
                clear(node);
                return;
            }
            if (!node) node = new Node();
            apply(node, l, r, x);
            return;
        }
        if (!node && x == 0) return;
        if (!node) node = new Node();
        push(node, l, r);
        ll m = (l + r) / 2;
        update(node->l, l, m, L, R, x);
        update(node->r, m + 1, r, L, R, x);
        node->val = merge(node->l ? node->l->val : 0,
                              node->r ? node->r->val : 0);
        if (node->val == 0 && !node->l && !node->r && !node->has_lazy) clear(node);
    }

    ll query(Node *node, ll l, ll r, ll L, ll R) {
        if (!node || R < l || r < L) return 0;
        if (L <= l && r <= R) return node->val;
        push(node, l, r);
        ll m = (l + r) / 2;
        return merge(query(node->l, l, m, L, R),
                         query(node->r, m + 1, r, L, R));
    }

    void update(ll L, ll R, ll x) { update(root, lo, hi, L, R, x); }

    ll query(ll L, ll R) { return query(root, lo, hi, L, R); }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll n, q; cin >> n >> q;
    Segtree st(0, n + 2);
    while (q --> 0) {
		ll cmd, x; cin >> cmd >> x;
		if (cmd == 1) {
			ll v; cin >> v;
			st.update(x, x, v);
		} else {
			cout << st.query(x, x) << '\n';
		}
	}
}
