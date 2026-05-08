#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n;
    cin >> n;
    unordered_map <string, ll> m;
    ll res = 0;
    stack <string> stk;
    for (ll i = 0; i < n; i++) {
        string s;
        cin >> s;
        m[s]++;
        if (m[s] > res) {
            res = m[s];
            stk.push(s);
        }
    }
    cout << stk.top() << endl;
    return 0;
}
