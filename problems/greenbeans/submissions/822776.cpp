#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
	int N; cin >> N;
    if (N==3) {
        int nums[N]; for (int i=0;i<N;i++) cin >> nums[i];
        if (nums[0]<=nums[1] or nums[0]<=nums[2]) {
            if (nums[0] > nums[1]) cout << 2;
            else cout << 3;
        }
        else cout << 1;
    }
    else {
        int nums[N]; for (int i=0;i<N;i++) cin >> nums[i];
        int diff[N-1];
        int d1 = nums[1]-nums[0]; int d2 = nums[2]-nums[1]; int d3 = nums[3]-nums[2];
        if ((d2==d3) and (d2!=d1)) cout << 1;
        else {
            int flag = 0;
            for (int i=0;i<N-1;i++) {
                if ((nums[i+1]-nums[0])%(i+1) != 0) {
                    cout << i+2;
                    flag++; break;
                }
                diff[i] = (nums[i+1]-nums[0])/(i+1);
            }
            
            if (!flag) {
                if (diff[0] == diff[1] && diff[0] != diff[2]) cout << 4;
                else if (diff[0] == diff[2] && diff[0] != diff[1]) cout << 3;
                else if (diff[1] == diff[2] && diff[0] != diff[1]) cout << 2;
                else {
                    int correct_diff = diff[0];
                    for (int i=3;i<N-1;i++) {
                        if (diff[i] != correct_diff) cout << i+2;
                    }
                }
            }
        }
    }
}
