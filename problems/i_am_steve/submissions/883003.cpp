#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    string s; cin >> s;
    int x; cin >> x;
    int n = s.size();
    vector<char> s2 = {};
    int total = 0;
    for (int i = 0; i < n; i ++) {
        if (s[i] != 'c') {
            s2.push_back(s[i]);
        } else if (!s2.empty() && s2.back() == 'm') {
    		s2.pop_back();
    		total += x;
		}
    }
    cout << total;
    return 0;
}