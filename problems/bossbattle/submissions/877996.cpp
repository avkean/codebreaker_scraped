#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second
const ll Z = 0;
ll n, q;
vector <pair <ll, ll>> vec;
ll ft[300005];

ll queries(ll p) {
    ll sum = 0;
    for(; p; p -= (p & (-p))) sum += ft[p];
    return sum;
}

void update(ll p, ll v) {
	for(; p <= 300005; p += (p & -p)) ft[p] += v;
}
int main () {
    ios_base::sync_with_stdio(0);
    cin.tie (0);cout.tie(0);
    cin >> n >> q;
    for (ll i = 0; i < n; i++) {
        ll a, b;
        cin >> a >> b;
        vec.push_back({a, b});
    }
    update(vec[0].s, vec[0].f);
    ll total = vec[0].f;
    ll ind = 1;
    ll mx = vec[0].s;
    while (q--) {
        //cout << "INPUT" << endl;
        ll a, b;
        cin >> a >> b;
        ll t = mx / a;
        if (mx % a != 0) {
            t++;
        }
        //cout << "additions" << endl;
        ll sum = 0;
        for (ll i = 0; i < t; i++) {
            ll rng = a * i;
            sum += total - queries(rng);
            //cout << queries(rng) << endl;
            //cout << total - queries(rng) << endl;
        }
        //cout << "res" << endl;
        //cout << sum << endl;
        while (sum < b && ind < n) {
            //cout << "ind: " << ind << endl;
            ll temp = vec[ind].s / a;
            mx = max(mx, vec[ind].s);
            if (vec[ind].s % a != 0) temp++;
            sum += temp * vec[ind].f;
            //cout << temp * vec[ind].f << endl;
            total += vec[ind].f;
            update(vec[ind].s, vec[ind].f);
            ind++;
        }
        if (sum >= b) {
            cout << ind << "\n";
        }
        else {
            cout << -1 << "\n";
        }
    }
    return 0;
}
