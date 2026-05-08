#include <bits/stdc++.h>
using namespace std;

int32_t main(){
	int n, k;
	std::cin >> n >> k;
	std::vector <int> arr(n), lis, right(n);
	for(int i=0; i<n; i++){
		std::cin >> arr[i];
	}
	
	for(int i=n-1; i>=0; i--){
		if(lis.empty() || lis.back() < -arr[i])	lis.push_back(-arr[i]);
		else *lower_bound(lis.begin(), lis.end(), -arr[i])=-arr[i];
		right[i]=(upper_bound(lis.begin(), lis.end(), -arr[i])-lis.begin());
	}
	
	lis.clear();
	int ans=0;
	for(int i=0; i<n-1; i++){
		if(lis.empty() || lis.back() < arr[i])	lis.push_back(arr[i]);
		else *lower_bound(lis.begin(), lis.end(), arr[i])=arr[i];
		ans=max(ans, (int)(lower_bound(lis.begin(), lis.end(), arr[i+1]+k)-lis.begin())+right[i+1]);
	}
	std::cout<< ans;
}
