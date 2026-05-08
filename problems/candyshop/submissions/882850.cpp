#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second
ll n, m, x, y;
vector <ll> rev;
struct node {
    node *left, *right;
    ll S, E, val, ind;
    node(ll S, ll E);
    void prop ();
    void build ();
    void update (ll i);
    pair <ll, ll> queries (ll l, ll r);
}*st;

node::node (ll S, ll E) {
    this -> S = S;
    this -> E = E;
    val = -1;
    ind = -1;
    left = right = nullptr;
}


void node::prop () {
    if (S == E) return;
    ll mid = (S + E) / 2;
    if (left == nullptr) {
        left = new node (S, mid);
        right = new node (mid + 1, E);
    }
}

void node::build () {
    if (S == E) {
        if (S >= n) {
            val = -1;
            ind = -1;
        }
        else {
            val = rev[S];
            ind = S;
        }
        return;
    }
    prop();
    left -> build();
    right -> build();
    if (left -> val >= right -> val) {
        val = left -> val;
        ind = left -> ind;
    }
    else {
        val = right -> val;
        ind = right -> ind;
    }
}

void node::update (ll i) {
    if (E < i || i < S) {
        return;
    }
    if (S == E) {
        val = -1;
        ind = -1;
        return;
    }
    prop();
    left -> update(i);
    right -> update(i);
    if (left -> val >= right -> val) {
        val = left -> val;
        ind = left -> ind;
    }
    else {
        val = right -> val;
        ind = right -> ind;
    }
}

pair <ll, ll> node::queries (ll l, ll r) {
    if (r < S || E < l) {
        return {-1, -1};
    }
    if (l <= S && E <= r) {
        return {val, ind};
    }
    prop();
    pair <ll, ll> a = left -> queries(l, r), b = right -> queries(l, r);
    if (a.f >= b.f) {
        return a;
    }
    else {
        return b;
    }
}

vector <vector <ll>> adj;
vector <ll> head;
vector <ll> tail;
vector <ll> dis;

ll ct;
vector <ll> q;
void dfs (ll a, ll p) {
    head[a] = ct;
    rev[ct] = a;
    ct++;
    for (auto i : adj[a]) {
        if (i != p) {
            dis[i] = dis[a] + 1;
            dfs(i, a);
        }
    }
    tail[a] = ct - 1;
}

bool csort (ll a, ll b) {
    return dis[a] > dis[b];
}

ll solve () {
    dis.clear();
    dis.resize(n, 0);
    adj.clear();
    adj.resize(n);
    head.clear();
    head.resize(n, 0);
    tail.clear();
    tail.resize(n, 0);
    rev.clear();
    rev.resize(n, 0);
    ct = 0;
    for (ll i = 1; i < n; i++) {
        ll a;
        cin >> a;
        adj[a].push_back(i);
    }
    dfs(0, 0);
    st -> build();
    q.clear();
    for (ll i = 0; i < m; i++) {
        q.push_back((x * i + y) % n);
    }
    sort(q.begin(), q.end(), csort);
    /*
    cout << "dis:" << endl;
    for (auto i : dis) {
        cout << i << " ";
    }
    cout << endl;
    for (auto i : q) {
        cout << i << " ";
    }
    cout << endl;
    cout << "ranges:" << endl;
    for (auto i : head) {
        cout << i << " ";
    }
    cout << endl;
    for (auto i : tail) {
        cout << i << " ";
    }
    cout << endl;
    cout << "search" << endl;
    */
    ll res = 0;
    for (ll i = 0; i < m; i++) {
        /*
        cout << "root:" << endl;
        cout << q[i] << endl;
        cout << "range: " << head[q[i]] << " - " << tail[q[i]] << endl;
        */
        pair <ll, ll> a = st -> queries (head[q[i]], tail[q[i]]);
        st -> update(a.s);
        if (a.f != -1) {
            res += a.f;
        }
    }
    return res;
}

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    st = new node (0, 200005);
    ll t;
    cin >> t;
    ll temp = 1;
    while (temp <= t) {
        cin >> n >> m >> x >> y;
        ll a = solve();
        cout << "Case #" << temp << ": " << a << "\n";
        temp++;
    }
    return 0;
}
