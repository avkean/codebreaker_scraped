#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int n;
    cin >> n;
    
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        long long p;
        cin >> p;
        sum += p;
    }
    
    // Win iff total sum is even
    if (sum % 2 == 0) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    
    return 0;
}