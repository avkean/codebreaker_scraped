#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    vector<pair<int,pair<int,int>>> x(n);
	for(int i = 0; i < n; i++){
		cin >> x[i].first;
	}
	for(int i = 0; i < n; i++){
		cin >> x[i].second.first;
	}
	for(int i = 0; i < n; i++){
		cin >> x[i].second.second;
	}
    // sort(x.begin(), x.end());
    // vector<pair<int,pair<int,int>>> f(n);
    // for(int i = 0; i < n; i++){
    //     f[i] = x[i];
    // }
	// int mini = INT_MAX;
    // for(int i = 0; i < n; i++){
    //     int c = (x[i].first / x[i].second.first);
    //     mini = min(mini, c);
    // }
    // for(int i = 0; i < n; i++){
    //     x[i].first -= x[i].second.first*mini;
    //     // cout << x[i].first << endl;
    // }
    // int mini2 = INT_MAX;
    // for(int i = 0; i < n; i++){
    //     int c = (x[i].first / x[i].second.second);
    //     mini2 = min(mini2, c);
    // }
    // x = f;
    // int mini3 = INT_MAX;
    // for(int i = 0; i < n; i++){
    //     int c = (x[i].first / x[i].second.second);
    //     mini3 = min(mini3, c);
    // }
    // for(int i = 0; i < n; i++){
    //     x[i].first -= x[i].second.second*mini;
    //     // cout << x[i].first << endl;
    // }
    // int mini4 = INT_MAX;
    // for(int i = 0; i < n; i++){
    //     int c = (x[i].first / x[i].second.first);
    //     mini4 = min(mini4, c);
    // }
    int l = 0, r = 1e9, ans = 0;
    // int m = max(mini+mini2, mini3+mini4);
    // cout << mini+mini2 << mini3+mini4 << endl;
    // int lK = (x[i].first - m*x[i].second.first) / (a[i] - b[i]);
    // int mK = (x[i] - m*b[i]) / (a[i] - b[i]);
    // for(int k = lK; k <= mK; k++){
    //     int t = INT_MAX;
    //     for(int i = 0; i < n; i++){
    //         if(x[i].first < k * x[i].second.first){
    //             t = -1;
    //             break;
    //         }
    //         t = min(t, (x[i].first - k * x[i].second.first) / x[i].second.second);
    //     }
    //     if(t < 0) break;
    //     ans = max(ans, k + t);
    // }
    while(l <= r){
        int m = (l + r) / 2;
        int L = 0, R = m; 
        bool flag = true;
        for(int i = 0; i < n; i++){
            long long X = x[i].first;
            long long A = x[i].second.first;
            long long B = x[i].second.second;
            if(A == B){
                if(m * A > X){
                    flag = false;
                    break;
                }
            }
            else if(A > B){
                int bound = (X - m*B) / (A - B);
                R = min(R, bound);
            }
            else{
                int bound = ceil((X - m*B) / (double)(A - B));
                L = max(L, bound);
            }
        }
        if(L <= R && flag){
            ans = m;
            l = m + 1;
        } else {
            r = m - 1;
        }
    }
	cout << ans << endl;
}

