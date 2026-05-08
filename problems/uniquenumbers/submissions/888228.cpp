#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define endl '\n'
#define endll cout << '\n'
#define sp ' '
#define pii pair<int,int>

int32_t main() {ios_base::sync_with_stdio(false);cin.tie(nullptr);cout.tie(nullptr);
    int n;
    cin >> n;
    unordered_set<string> s;
    for (int i = 0; i < n; i++){
        string x;
        cin >> x;
        s.insert(x);
    }
    cout << s.size();
}