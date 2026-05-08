#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("Ofast")

typedef long long ll;
#define pb push_back

struct Treap {
    struct Node {
        int val;      // stores 0..25 for 'a'..'z'
        int sz;
        int prior;
        int add;      // lazy add
        bool rev;     // lazy reverse
        Node *l, *r;
        Node(int v): val(v), sz(1), prior(rand()), add(0), rev(0), l(nullptr), r(nullptr) {}
    };

    Node* root = nullptr;

    int sz(Node* t) { return t ? t->sz : 0; }

    void upd(Node* t) {
        if (!t) return;
        t->sz = 1 + sz(t->l) + sz(t->r);
    }

    void apply_add(Node* t, int x) {
        if (!t) return;
        t->add = (t->add + x) % 26;
        t->val = (t->val + x) % 26;
    }

    void apply_rev(Node* t) {
        if (!t) return;
        t->rev ^= 1;
        swap(t->l, t->r);
    }

    void push(Node* t) {
        if (!t) return;
        if (t->add) {
            if (t->l) apply_add(t->l, t->add);
            if (t->r) apply_add(t->r, t->add);
            t->add = 0;
        }
        if (t->rev) {
            if (t->l) apply_rev(t->l);
            if (t->r) apply_rev(t->r);
            t->rev = 0;
        }
    }

    Node* merge(Node* a, Node* b) {
        if (!a) return b;
        if (!b) return a;
        if (a->prior > b->prior) {
            push(a);
            a->r = merge(a->r, b);
            upd(a);
            return a;
        } else {
            push(b);
            b->l = merge(a, b->l);
            upd(b);
            return b;
        }
    }

    void split(Node* t, int k, Node*& a, Node*& b) {
        if (!t) { a = b = nullptr; return; }
        push(t);
        int ls = sz(t->l);
        if (k <= ls) {
            split(t->l, k, a, t->l);
            b = t;
        } else {
            split(t->r, k - ls - 1, t->r, b);
            a = t;
        }
        upd(t);
    }

    Node* build_from_string(const string &s) {
        Node* t = nullptr;
        for (char c : s) {
            t = merge(t, new Node(c - 'a'));
        }
        return t;
    }

    void inorder_collect(Node* t, string &out) {
        if (!t) return;
        push(t);
        inorder_collect(t->l, out);
        out.pb(char('a' + t->val));
        inorder_collect(t->r, out);
    }

    // ---------------- Operations ----------------
    void cut_paste(int l, int r, int pos) {
        Node *A, *B, *mid, *C;
        split(root, l - 1, A, B);
        split(B, r - l + 1, mid, C);
        Node* merged = merge(A, C);
        Node *L, *R;
        split(merged, pos, L, R);
        root = merge(merge(L, mid), R);
    }

    void range_add(int l, int r, int x) {
        x = (x % 26 + 26) % 26;
        Node *A, *B, *mid, *C;
        split(root, l - 1, A, B);
        split(B, r - l + 1, mid, C);
        if (mid) apply_add(mid, x);
        root = merge(merge(A, mid), C);
    }

    void range_rev(int l, int r) {
        Node *A, *B, *mid, *C;
        split(root, l - 1, A, B);
        split(B, r - l + 1, mid, C);
        if (mid) apply_rev(mid);
        root = merge(merge(A, mid), C);
    }
};

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    srand((unsigned)chrono::high_resolution_clock::now().time_since_epoch().count());

    string s; cin >> s;
    int Q; cin >> Q;

    Treap T;
    T.root = T.build_from_string(s);

    while (Q--) {
        int type; cin >> type;
        if (type == 1) {
            int l, r, pos; cin >> l >> r >> pos;
            T.cut_paste(l, r, pos);
        } else if (type == 2) {
            int l, r; ll x; cin >> l >> r >> x;
            T.range_add(l, r, (int)x);
        } else if (type == 3) {
            int l, r; cin >> l >> r;
            T.range_rev(l, r);
        }
    }

    string ans;
    ans.reserve(T.sz(T.root));
    T.inorder_collect(T.root, ans);
    cout << ans;
}
