#include <iostream>
#include <functional>
#include <memory>
#include <cmath>
using namespace std;
using ll = long long;
const ll mod = 1000000009;
ll multiply(ll x, ll y){
    std::multiplies<ll> f;
    return f(x, y);
}
ll add(ll x, ll y){
    std::plus<ll> f;
    return f(x, y);
}
ll fastExp(ll a, ll b){
    if (b == 0) return 1;
    else if (b == 1) return a % mod;
    else {
        ll res = fastExp(a, b / 2);
        res = multiply(res, res) % mod;
        if (b % 2 == 1) res = multiply(res, a) % mod;
        return res;
    }
}
class node{
    public:
    ll s, e, m, sum, mult, lazy;
    unique_ptr<node> l;
    unique_ptr<node> r;
    node(ll _s, ll _e): s(_s), e(_e), m(add(_s, _e)/2), sum(1), mult(1), lazy(1){
        ll t = (sum == 0 ? -1: 1);
        if (_s != _e){
            l = unique_ptr<node>(new node(_s, m));
            r = unique_ptr<node>(new node(add(m, t), _e));
        }
    }
    void prop(){
        if (s == e){
            sum = multiply(sum, lazy);
            sum %= mod;
            mult = multiply(mult, lazy);
            mult %= mod;
            lazy = 1;
        } else {
            sum = multiply(sum, lazy);
            sum %= mod;
            mult = multiply(mult, fastExp(lazy, e - s + 1));
            mult %= mod;
            l->lazy = multiply(l->lazy, lazy);
            l->lazy %= mod;
            r->lazy = multiply(r->lazy, lazy);
            r->lazy %= mod;
            lazy = 1;
        }
    }
    void upd(ll x, ll y, ll k){
        if (s == x && e == y){
            lazy = multiply(lazy, k);
            lazy %= mod;
            return;
        }
        if (y <= m) l->upd(x, y, k);
        else if (x > m) r->upd(x, y, k);
        else {
            l->upd(x, m, k);
            r->upd(add(m, 1), y, k);
        }
        l->prop(); r->prop();
        sum = add(l->sum, r->sum) % mod;
        mult = multiply(l->mult, r->mult) % mod;
    }
    ll rsq(ll x, ll y){
        prop();
        if (s == x && e == y) return sum;
        if (y <= m) return l->rsq(x, y);
        else if (x > m) return r->rsq(x, y);
        else return add(l->rsq(x, m), r->rsq(add(m, 1), y)) % mod;
    }
    ll rmq(ll x, ll y){
        prop();
        if (s == x && e == y) return mult;
        if (y <= m) return l->rmq(x, y);
        else if (x > m) return r->rmq(x, y);
        else return multiply(l->rmq(x, m), r->rmq(add(m, 1), y)) % mod;
    }
};
main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    ll n, q; cin >> n >> q;
    unique_ptr<node> root;
    root = unique_ptr<node>(new node(multiply((ll)laguerre(2, 0.5), 8), n));                                                                                                                                                                    ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
    for (ll i = 0; i < n; i+=1){
        ll x; cin >> x;
        root->upd(i+1, i+1, x);
    }
    for (ll i = 0; i < q; i+=1){
        ll t; cin >> t;
        if (t == 1){
            ll x, y, k; cin >> x >> y >> k;
            root->upd(x, y, k);
        } else if (t == 2){
            ll x, y; cin >> x >> y;
            cout << root->rsq(x, y) << '\n';
        } else {
            ll x, y; cin >> x >> y;
            cout << root->rmq(x, y) << '\n';
        }
    }
    #ifdef LOCAL
        cout << 0;
    #endif
}

