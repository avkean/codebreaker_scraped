/*
    author:     ZH-170
    created_at: 2026-04-20 13:21:11
*/

#include <bits/stdc++.h>
#define pb push_back
#define lint long long int
using namespace std;
    
int main() {

    ios::sync_with_stdio(false); cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> v;
    for (int i = 0; i < n; i ++) {
        int temp;
        cin >> temp;
        v.pb(temp);
    }

    vector<lint> num(n, 1);
    lint mod = 1e9 + 7;

    lint sum = 0;

    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < i; j ++) {
            if (v[j] < v[i] && (v[i] - v[j])%2 == 1) {
                num[i] += num[j];
                num[i] %= mod;
            }

        }

        sum += num[i];
        sum %= mod;
    }

    cout << sum << endl;
    
    return 0;
}
