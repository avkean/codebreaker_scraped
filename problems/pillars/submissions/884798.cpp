#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 

using namespace std;
using namespace __gnu_pbds; 

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#define ll long long
#define ull unsigned long long
#define llll __int128
#define ld long double
#define pll pair<ll, ll>
#define pii pair<int, int>	
#define coutpair(p) cout << p.first << " " << p.second << "|"

template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

struct node{
    int s, e, m;
    ll val;
    ll lazy;
    node *l, *r;

    ll merge(ll lv, ll rv){
        return min(lv, rv);
    }

    node (int S, int E){
        s = S, e = E, m = (s+e)>>1;
        lazy = 0; //change according to sentinel value
        if (s == e) val = 0;
        l = r = nullptr;
    }

    void create(){
        if (s != e && l == nullptr){
            l = new node(s, m), r = new node(m+1, e);
            val = merge(l->val, r->val);
        }
    }
 
    void propagate(){ //change += to = for range set
        if (lazy == 0) return;
        create();
        val += lazy; //val += lazy for range set
        if (s != e){
            l->lazy += lazy;
            r->lazy += lazy;
        }
        lazy = 0;
    }

    void update(int S, int E, ll V){ //change += to = for range set
        if (S > E) return;
        propagate();
        if (s == S && e == E) lazy += V;
        else{
            create();
            if (E <= m) l->update(S, E, V);
            else if (m < S) r->update(S, E, V);
            else l->update(S, m, V), r->update(m+1, E, V);
            l->propagate(), r->propagate();
           
            val = merge(l->val, r->val);
        }
    }

    ll query(int S, int E){
        propagate();
        if (s == S && e == E) return val;
        create();
        if (E <= m) return l->query(S, E);
        else if (S >= m+1) return r->query(S, E);
        else return merge(l->query(S, m), r->query(m+1, E));
    }
} *root = new node(1, 2e5);

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    ll n; cin >> n;
    ll a[n];
    for (int i=0; i<n; i++) cin >> a[i];

    for (int i=0; i<n; i++) root->update(a[i]+1, n, 1);
    
    for (int i=0; i<n; i++){
        root->update(a[i]+1, n, -1);
        root->update(1, a[i]-1, 1);
        ll ans = root->query(1, n);
        // for (int j=1; j<=5; j++) cout << root->query(j, j) << " ";
        // cout << "\n";
        cout << ans << "\n";
    }
    
    return 0;
}