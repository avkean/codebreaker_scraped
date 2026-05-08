#include <bits/stdc++.h>
#define ll long long
using namespace std;


int main(){
	ll mod=676767677;
	ll n;
	cin>>n;
	ll arr[n+1]={};
	if(n>=6)arr[6]=1;
	if(n>=7)arr[7]=1;
	for(ll i=8;i<=n;i++){
		arr[i]=(arr[i-6]+arr[i-7])%mod;
	}
	cout<<arr[n]<<endl;
}
