#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned long long

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n;
    cin >> n;

    map<ll, ll> m;

    for (ll i = 0; i < n; ++i)
    {
        ll a, b;
        cin >> a >> b;

        if (a == 1) {
            ++m[b];
        }
        else if (a == 2) {
            --m[b];
            if (m[b] == 0) {
                m.erase(b);
            }
        } 
        else if (a == 3) {
            if (m.lower_bound(b) != m.end()) {
                cout << (*m.lower_bound(b)).first << "\n";
            }   
            else {
                cout << -1 << "\n"; 
            }
        }
    }
    
    return 0;
}
