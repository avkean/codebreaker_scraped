

#include <bits/stdc++.h>
using namespace std;
#define int long long


int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
    
	int n, k;
	
	cin >> n >> k;
	
	vector<int> a(n); for (int i = 0; i < n; i++) cin >> a[i];
	int low = *min_element(a.begin(), a.end()), high = *max_element(a.begin(), a.end()) * (k + 1);
	int ans = low;
	
	while (low <= high){
		int mid = (low + high) / 2;
		
		int money_required = 0; // money to get every soldier to at least mid power
		
		
		for (int soldier: a){
			if (soldier < mid){
				// add how much is 
				money_required += (mid - 1) / soldier;
				if (money_required > k) break; 
			}
			
		}
		
		if (money_required > k){high = mid - 1;}
		else{ans = mid; low = mid + 1;} 
	}
	
    cout << ans;
    
    
    
    
    
    
    
    
    
    
    
    
}
