#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    long long n, q;
    long long l, r;
    cin >> n >> q;
    vector<long long> a(n);
    vector<long long> prefixSum(n);
    cin >> a[0];
    prefixSum[0] = a[0];
    for (long long i = 1; i < n; i++){
        cin >> a[i];
        prefixSum[i] = prefixSum[i - 1] + a[i];
    }
    
    for (long long i = 0; i < q; i++){
        cin >> l >> r;
        if (l == 1){
            cout << prefixSum[r - 1] << '\n';
        } else {
            cout << prefixSum[r - 1] - prefixSum[l - 2] << '\n';
        }
    }
    return 0;
}