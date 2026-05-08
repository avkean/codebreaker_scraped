#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn = 3e5 + 5;

ll n;
ll a[maxn], b[maxn], dp[maxn];

struct line {
    ll m, c;
    line(ll _m = 0, ll _c = LLONG_MIN) { m = _m; c = _c; }
    ll operator()(ll x) { return m * x + c; }
};

struct node {
    ll s, e, m;
    line ln;
    node *l = nullptr, *r = nullptr;
    node(ll _s, ll _e) {
        s = _s; e = _e; m = (s + e) / 2;
    }
    void push() {
        if(!l && s + 1 < e) {
            l = new node(s, m);
            r = new node(m, e);
        }
    }
    void upd(line newLine) {
        ll left = s, mid = m, right = e;
        bool lft = ln(left) > newLine(left);
        bool midt = ln(mid) < newLine(mid);
        if(midt) swap(ln, newLine);
        if(s + 1 == e) return;
        push();
        if(ln(left) < newLine(left)) l->upd(newLine);
        else if(ln(right) < newLine(right)) r->upd(newLine);
    }
    ll qry(ll x) {
        if(s + 1 == e) return ln(x);
        push();
        if(x <= m) return max(ln(x), l->qry(x));
        else return max(ln(x), r->qry(x));
    }
};

node* root = new node(1, 1000001); // B[i] ∈ [1,1e6]

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];
    for(int i = 1; i <= n; i++) cin >> b[i];

    dp[1] = 0;
    root->upd(line(a[1], dp[1]));

    for(int i = 2; i <= n; i++) {
        dp[i] = root->qry(b[i]);
        root->upd(line(a[i], dp[i]));
    }
    cout << dp[n] << "\n";
}