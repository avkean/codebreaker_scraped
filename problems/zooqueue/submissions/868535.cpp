#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(void){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int n;
	cin>>n; 
	int a[n], pre[n];
	cin>>a[0];
	pre[0]=a[0];
	for (int i=1;i<n;i++){
		cin>>a[i];
		pre[i]=max(a[i],pre[i-1]);
	}
	stack<int>mon;
	for (int i=0;i<n;i++){
		while (!mon.empty()&&a[i]<a[mon.top()]){
			mon.pop();
		}
		if(mon.empty()||mon.top()==0){
			mon.push(i);
			continue;
		}
		//cout<<i<<' '<<mon.top();
		if(pre[mon.top()]>a[i]){
			printf("seven years of misfortune");
			return 0;
		}
		mon.push(i);
	}
	printf("safe and sound");
}
