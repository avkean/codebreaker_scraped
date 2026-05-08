#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    ll n, k;
    cin >> n >> k;
    string str;
    cin >> str;
    vector <ll> vec;
    vec.resize(n);
    for (ll i = 0; i < n; i++) {
        vec[i] = str[i] - '0';
    }
    if (k == n - 1) {
        ll lol = LLONG_MAX;
        for (ll i = 0; i < n; i++) {
            lol = min(lol, vec[i]);
        }
        cout << lol << endl;
        return 0;
    }

    ll val = LLONG_MAX, ind = 0;
    for (ll i = 0; i <= k; i++) {
        if (vec[i] != 0) {
            if (vec[i] < val) {
                val = vec[i];
                ind = i;
            }
        }
    }
    cout << val;
    k -= ind;
    ind++;
    stack <ll> stk;
    while (ind < n) {
        //cout << "ind: " << ind << endl;
        while (k > 0) {
            if (stk.empty()) {
                break;
            }
            if (stk.top() > vec[ind] && k > 0) {
                //cout << "pop: " << stk.top() << ", " << k << "  ";
                stk.pop();
                k--;
            }
            else {
                break;
            }
        }
        stk.push(vec[ind]);
        //cout << "push: " << vec[ind] << endl;
        ind++;
    }
    vector <ll> res;
    while (!stk.empty()) {
        res.push_back(stk.top());
        stk.pop();
    }
    for (ll i = res.size() - 1; i >= k; i--) {
        cout << res[i];
    }
    cout << endl;
    return 0;
}
