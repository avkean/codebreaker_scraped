#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int N = 0;
    cin >> N;
    vector<pair<int, string>> combined;
    for (int x = 0; x < N; x++) {
        string s;
        cin >> s;
        combined.push_back({(int)s.length(), s});
    }
    stable_sort(combined.begin(), combined.end(), [](auto& a, auto& b) {return a.first > b.first;});
    for (int x = 0; x < combined.size(); x++){
        cout << combined[x].second << "\n";
    }
}