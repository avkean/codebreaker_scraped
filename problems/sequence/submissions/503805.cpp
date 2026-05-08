#include <bits/stdc++.h>
using namespace std;
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n;
	cin >> n;
	long long arr[n];
	for(int i=0; i<n; i++) cin >> arr[i];
	long long ans1=0,ans2=0,cur=0;
	for(int i=0; i<n; i++){
		cur+=arr[i];
		if(i%2==0){
			if(cur<=0){
				ans1+=1-cur;
				cur=1;
			}
		}
		else{
			if(cur>=0){
				ans1+=cur+1;
				cur=-1;
			}
		}
	}
	cur=0;
	for(int i=0; i<n; i++){
		cur+=arr[i];
		if(i%2==1){
			if(cur<=0){
				ans2+=1-cur;
				cur=1;
			}
		}
		else{
			if(cur>=0){
				ans2+=cur+1;
				cur=-1;
			}
		}
	}
	cout << min(ans1,ans2);
}
