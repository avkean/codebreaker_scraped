#include <bits/stdc++.h>
using namespace std;
#define int long long 

int32_t main(){

int a,b;
cin>>a>>b;
vector<int> v(a,0);
int dp[b+1]={};
dp[0]=1;
for (int i=0; i<a; i++){
	cin>>v[i];
}	
for (int j=0; j<a; j++){
	for (int i=v[j]; i<=b; i++){
		dp[i]+=dp[i-v[j]];
		dp[i]%=13371337;
		
		
	}
}
cout<<dp[b]<<endl;
}
