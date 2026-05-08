#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second

ll n, k, q;
set <pair <ll, ll>> s;
ll res = 0;
ll calc (ll l, ll r) {
    ll temp = r - l + 1;
    if (temp - k + 1 > 0) {
        return temp - k + 1;
    }
    return 0;
}

void update (ll a) {
    auto id = s.upper_bound({a, LLONG_MAX});
    pair <ll, ll> nxt = *id;
    // smallest case
    if (id == s.begin()) {
        if (nxt.f == a + 1) {
            res -= calc(nxt.f, nxt.s);
            res += calc(a, nxt.s);
            s.erase(nxt);
            s.insert({a, nxt.s});
        }
        else {
            res += calc(a, a);
            s.insert({a, a});
        }
        return;
    }
    pair <ll, ll> cur = *prev(id);
    // largest case
    if (id == s.end()) {
        if (cur.s >= a) {
            res -= calc(cur.f, cur.s);
            s.erase(cur);
            res += calc(cur.f, a - 1);
            s.insert({cur.f, a - 1});
            if (cur.s > a) {
                res += calc(a + 1, cur.s);
                s.insert({a + 1, cur.s});
            }
        }
        else {
            if (cur.s == a - 1) {
                res -= calc(cur.f, cur.s);
                s.erase(cur);
                res += calc(cur.f, a);
                s.insert({cur.f, a});
            }
            else {
                res += calc(a, a);
                s.insert({a, a});
            }
        }
        return;
    }
    // normal case
    if (cur.s >= a) {
        res -= calc(cur.f, cur.s);
        s.erase(cur);
        res += calc(cur.f, a - 1);
        s.insert({cur.f, a - 1});
        if (cur.s > a) {
            res += calc(a + 1, cur.s);
            s.insert({a + 1, cur.s});
        }
    }
    else {
        if (cur.s == a - 1 && nxt.f == a + 1) {
            res -= calc(cur.f, cur.s);
            res -= calc(nxt.f, nxt.s);
            s.erase(cur);
            s.erase(nxt);
            res += calc(cur.f, nxt.s);
            s.insert({cur.f, nxt.s});
        }
        else if (cur.s == a - 1) {
            res -= calc(cur.f, cur.s);
            s.erase(cur);
            res += calc(cur.f, a);
            s.insert({cur.f, a});
        }
        else if (nxt.f == a + 1) {
            res -= calc(nxt.f, nxt.s);
            s.erase(nxt);
            res += calc(a, nxt.s);
            s.insert({a, nxt.s});
        }
        else {
            res += calc(a, a);
            s.insert({a, a});
        }
    }
    return;
}
int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin >> n >> k >> q;
    s.insert({0, n - 1});
    res += calc(0, n - 1);
    while (q--) {
        ll a;
        cin >> a;
        a--;
        update(a);
        cout << res << "\n";
    }
    return 0;
}
