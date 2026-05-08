#include <bits/stdc++.h>
using namespace std;
#define ll long long
ll n;
vector <ll> vec;
struct node {
    node *left, *right;
    ll S, E, pos, neg;
    node (ll S, ll E);
    void prop ();
    void n_update (ll i, ll v);
    void p_update (ll i, ll v);
    ll n_queries (ll l, ll r);
    ll p_queries (ll l, ll r);
}*st;

node::node (ll S, ll E) {
    this -> S = S;
    this -> E = E;
    pos = 0;
    neg = 0;
    left = right = nullptr;
}

void node:: prop () {
    if (S == E) return;
    ll mid = (S + E) / 2;
    if (left == nullptr) {
        left = new node (S, mid);
        right = new node (mid + 1, E);
    }
    return;
}

void node::n_update (ll i, ll v) {
    if (i < S || E < i) return;
    if (S == E) {
        neg += v;
        return;
    }
    prop();
    left -> n_update(i, v);
    right -> n_update(i, v);
    neg = left -> neg + right -> neg;
}

void node::p_update (ll i, ll v) {
    if (i < S || E < i) return;
    if (S == E) {
        pos += v;
        return;
    }
    prop();
    left -> p_update(i, v);
    right -> p_update(i, v);
    pos = left -> pos + right -> pos;
}

ll node::n_queries (ll l, ll r) {
    if (r < S || E < l) {
        return 0;
    }
    if (l <= S && E <= r) {
        return neg;
    }
    prop();
    return left -> n_queries(l, r) + right -> n_queries(l, r);
}

ll node::p_queries (ll l, ll r) {
    if (r < S || E < l) {
        return 0;
    }
    if (l <= S && E <= r) {
        return pos;
    }
    prop();
    return left -> p_queries(l, r) + right -> p_queries(l, r);
}

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> n;
    vec.push_back(0);
    for (ll i = 0; i < n; i++) {
        ll a;
        cin >> a;
        vec.push_back(a);
    }
    st = new node (0, 1e9);
    st -> p_update(0, 1);
    ll res = 0;
    ll sum = 0;
    for (ll i = 1; i <= n; i++) {
        if (i % 2 == 0) {
            sum += vec[i];
        }
        else {
            sum -= vec[i];
        }
        if (sum < 0) {
            res += st -> n_queries(-sum, -sum);
            st -> n_update(-sum, 1);
        }
        else {
            res += st -> p_queries(sum, sum);
            st -> p_update(sum, 1);
        }
    }
    cout << res << endl;
    return 0;
}
