#include <bits/stdc++.h>
using namespace std;
 
int lis(vector<int> nums) {
    int n = nums.size();
    vector<int> ans;
    ans.push_back(nums[0]);
    for (int i = 1; i < n; i++) {
        if (nums[i] > ans.back()) {
            ans.push_back(nums[i]);
        }
        else {
            int low = lower_bound(ans.begin(), ans.end(),nums[i]) - ans.begin();
            ans[low] = nums[i];
        }
    }
    return ans.size();
}
int main() {
    int n,m; cin >> n >> m;
    int a[n]; for (int i = 0 ;i < n; i++) cin >> a[i];
    int ord[n]; for (int i = 0; i < n; i++) ord[a[i]-1]=i;
    while (m--) {
        vector<int> b(n); for (int i = 0; i < n; i++) cin >> b[i];
        for (int i = 0; i < n; i++) b[i]=ord[b[i]-1];
        cout << lis(b) << '\n';
    }
}