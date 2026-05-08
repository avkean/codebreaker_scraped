#include <bits/stdc++.h>
using namespace std;
const long long mod=998244353;
long long fact[200005];
long long expo(long long a, long long b){
	if(b==0) return 1;
	long long ret=expo(a,b>>1ll);
	ret=ret*ret%mod;
	if(b&1ll) ret=ret*a%mod;
	return ret;
}
long long nck(int n, int k){
	if(k>n) return 0;
	return fact[n]*expo(fact[k],mod-2)%mod*expo(fact[n-k],mod-2)%mod;
}
int main(){
	fact[0]=1;
	for(long long i=1; i<200005; i++) fact[i]=fact[i-1]*i%mod;
    int n,m;
    cin >> n >> m;
    int arr[n],pos[n+1];
    for(int i=0; i<n; i++){
		cin >> arr[i];
		pos[arr[i]]=i+1;
	}
	pos[n]=0;
	int part=0;
	for(int i=0; i<n-1; i++){
		if(pos[arr[i]+1]>pos[arr[i+1]+1]) part++;
	}
	long long ans=0;
	for(int i=part; i<n; i++){
		ans+=nck(m,i+1)*nck(n-1-part,i-part)%mod;
		ans%=mod;
	}
	cout << ans;
}
