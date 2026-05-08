#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using pii = pair<ll, ll>;
using tup = tuple<ll, ll, ll>;

const ll nx = 5e5+5;
const ll INF = 1e9;

ll n, q, ans, sz = INF;
ll l[nx], r[nx], x[nx];
vector<tup> sl;
set<ll> s;

int main()
{
    cin.tie(NULL)->sync_with_stdio(false);
    cin >> n >> q;
    for(int i=1;i<=q;i++) {
        cin >> l[i] >> r[i] >> x[i];
        sl.push_back({l[i], x[i], i});        
        sl.push_back({r[i] + 1, -x[i], i});
        // { pos, val, idx }
    }

    sort(sl.begin(), sl.end());

    ll cur = 0;
    for(auto& [pos, val, idx] : sl) {
        if(val > 0) s.insert(idx);
        else s.erase(s.find(idx));
        cur += val;
        // cout << "INFO : " << pos << ' ' << val << ' ' << idx << '\n';
        if(cur >= ans) {
            ll len = *s.rbegin() - *s.begin() + 1;
            // cout << "cur : " << cur << '\n';
            // cout << *s.rbegin() << ' ' << *s.begin() << '\n';
            sz = len;
            if(cur == ans) {
                sz = min(sz, len);
            }
            else {
                ans = cur;
                sz = len;
            }
        }
    }

    cout << ans << ' ' << sz;

    return 0;
}