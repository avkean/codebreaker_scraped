#include <iostream>
#include <vector>
#include <algorithm>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
	cout.tie(0);
    
    int n, k;
    cin >> n >> k;
    vector<int> p(n), x(n);
    for(int i=0; i < n; i++){
		cin >> p[i];
	}
    for(int i = 0;i < n; i++){
		cin >> x[i];
	}
    sort(p.begin(), p.end());
    sort(x.begin(), x.end());
    
    int i = 0;
    int j = n-1;
    int ans = -1;
    
    while(i < n and j >= 0) {
        int sum = p[i] + x[j];
        if(sum <= k) {
            ans = max(ans, sum); 
            i++; 
        } else {
            j--; 
        }
    }
    
    cout << ans;
}
