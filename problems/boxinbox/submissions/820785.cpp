#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#define ll long long
#define ull unsigned long long
#define ld long double
#define pll pair<ll, ll>
#define pii pair<int, int>
#define coutpair(p) cout << p.first << " " << p.second << "|"

template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

ll n;
ll h[200005], w[200005], d[200005];

struct node{
    int s, e, m;
    ll val;
    node *l, *r;

    ll merge(ll lv, ll rv){
        return max(lv, rv);
    }
    
    node (int S, int E){
        s = S, e = E, m = (s+e)>>1;
        if (s == e){
            val = 0;
            l = r = nullptr;
        }
        else{
            l = new node(s, m), r = new node(m+1, e);
            val = merge(l->val, r->val);
        }
    }

    void update(int x, ll V){
        if (s == e){
            val = V;
            return;
        }
        if (x <= m) l->update(x, V);
        else r->update(x, V);
        val = merge(l->val, r->val);
    }

    ll query(int S, int E){
        if (s == S && e == E) return val;
        if (E <= m) return l->query(S, E);
        else if (S >= m+1) return r->query(S, E);
        else return merge(l->query(S, m), r->query(m+1, E));
    }
} *root = new node(0, 6e5+30);

struct custom_hash {
    static uint64_t splitmix64(uint64_t x){
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};

gp_hash_table<ll, ll, custom_hash> dis;
void discr(){
    vector<ll> unq_v;
    unq_v.reserve(3*n);
    for (int i=1; i<=n; i++) unq_v.push_back(h[i]);
    for (int i=1; i<=n; i++) unq_v.push_back(w[i]);
    for (int i=1; i<=n; i++) unq_v.push_back(d[i]);
    sort(unq_v.begin(), unq_v.end());
    unq_v.erase(unique(unq_v.begin(), unq_v.end()), unq_v.end());
    for (int i=0; i<unq_v.size(); i++) dis[unq_v[i]] = i;
}

struct box{
    ll hg, wd, dp;
};

bool cmp(box&i, box&j){
    if (i.hg == j.hg) return i.wd < j.wd;
    else return i.hg > j.hg;
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n;
    for (int i=1; i<=n; i++) cin >> h[i], cin >> w[i], cin >> d[i];
    discr();
    vector<box> v;
    for (int i=1; i<=n; i++){
        box x = {dis[h[i]], dis[w[i]], dis[d[i]]};
        if (x.wd > x.hg) swap(x.wd, x.hg);
        if (x.dp > x.wd) swap(x.dp, x.wd);
        if (x.wd > x.hg) swap(x.wd, x.hg);
        v.push_back(x);
    }
    // for (auto it : v) cout << it.hg << " " << it.wd << " " << it.dp << "\n";
    sort(v.begin(), v.end(), cmp);

    string ans = "No";
    root->update(v[0].wd, v[0].dp);
    for (int i=1; i<n; i++){
        ll mx = root->query(v[i].wd+1, 3*n+20);
        if (v[i].dp < mx){
            ans = "Yes";
            break;
        }
        ll cv = root->query(v[i].wd, v[i].wd);
        if (v[i].dp > cv) root->update(v[i].wd, v[i].dp);
    }

    cout << ans;

    return 0;
}