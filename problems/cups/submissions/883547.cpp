#include <bits/stdc++.h>
using namespace std;
#define int long long 

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Q; 
	cin >> Q;
    int rain = 0;
    set <int> uset;
    for (int i = 0; i < Q; i++) {
        int N, X;
		cin >> N >> X;
        if (N == 1) {
            if (uset.find(X - rain) != uset.end())
                cout << "YES" << "\n";
            else
             	cout << "NO" << "\n";
            
        } else if (N == 2) {
            uset.insert(X - rain);
        } else {
            rain += X;
        }
    }
    return 0;
}