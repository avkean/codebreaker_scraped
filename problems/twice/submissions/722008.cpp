#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
	int n,k; cin >> n >> k;
    int nums[n];
    for (int i=0;i<n;i++) cin >> nums[i];
    sort(nums, nums + n);
    int start=0;int end=n-1;
    int result = 0;
    while (start < end) {
        if (nums[start] + nums[end] <= k) {
            result += end-start;
            start++;
        } else {
            end--;
        }
    }
    cout << result;
}