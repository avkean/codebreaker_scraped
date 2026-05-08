#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // greedy: let elements be as close to eachother so that their abs diffs < D
    // hence sort the vector
    long long n, q, d;
    cin >> n >> q;
    vector<long long> a(n);
    for (long long i = 0; i < n; i++){
        cin >> a[i];
    }
    sort(a.begin(), a.end());
    vector<long long> diff(n-1);
    for (long long i = 0; i < n-1; i++){
        diff[i] = a[i + 1] - a[i];
    }
    sort(diff.begin(), diff.end());
    vector<long long> prefixSum(n-1);
    prefixSum[0] = diff[0];
    for (long long i = 1; i < n-1; i++){
        prefixSum[i] = prefixSum[i-1] + diff[i];
    }
    long long idx, ans;
    for (long long i = 0; i < q; i++){
        cin >> d;
        auto it = upper_bound(diff.begin(), diff.end(), d);
        if (it == diff.begin()){
            ans = d * (n-1);
        } else {
            idx = it - diff.begin();
            //cout << prefixSum[idx] << '\n';
            ans = prefixSum[idx - 1] + (n - idx - 1) * d;
        }
        cout << ans << '\n';
    }
    return 0;
}

//diff array, sort it, lower bound, prefix sum