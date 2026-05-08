#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int N;
    cin >> N;
    vector<int> v(N);
    for (int i=0;i<N;i++) cin >> v[i];
    int mi=LLONG_MAX;
    int count=0;
    for (int i=N-1;i>=0;i--){
        if (v[i]<mi){
            count++;
            mi=v[i];
        }
    }
    cout << count << "\n";
}
