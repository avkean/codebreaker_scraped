#include <bits/stdc++.h>
#define int long long
using namespace std;

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int n, k;
    cin >> n >> k;
    vector<int> A(n);
    for (int i = 0; i < n; i++) cin >> A[i];
    set<int> s;
    for (int i = 0; i < k; i++) s.insert(A[i]);
    cout << *(--s.end()) - *s.begin() << " ";
    for (int i = k; i < n; i++){
        s.erase(A[i - k]);
        s.insert(A[i]);
        cout << *(--s.end()) - *s.begin() << " ";
    }

    return 0;
}