#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main(){
	int n, count=0, dummy=0; cin>>n;
	vector<int> a(n);
	for(int i=0; i<n; i++){
		cin>>a[i];
		}
	sort(a.begin(), a.end());
	if(n % 2 == 1){
	while(dummy <= n/2 and a.back() > 0){
		count+=a.back();
		a.pop_back();
		dummy++;
		}}
	else{
	while(dummy < n/2 and a.back() > 0){
		count+=a.back();
		a.pop_back();
		dummy++;
	}
		}
	cout<<count;
	}
