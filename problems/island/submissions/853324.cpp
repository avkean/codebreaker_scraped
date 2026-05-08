#include<bits/stdc++.h>
using namespace std;
const int N=1e6+1,M=2e5+1;
typedef long long ll;
ll n,m,cnt[N];
vector<ll> v[M];
void dfs(ll x,ll fa){
	if(v[x].size()>=1) cnt[v[x].size()-1]+=1;
	for(auto i:v[x]){
		if(i==fa) continue;
		dfs(i,x);
	}
}
int main(){
	cin>>n>>m;
	for(int i=1;i<=n+m-1;i++){
		ll a,b;
		cin>>a>>b;
		v[a].push_back(b);
		v[b].push_back(a);
	}
	dfs(n+m,n+m);
	for(int i=n+m;i>=1;i--){
		cnt[i]+=cnt[i+1];
	}
	for(int i=1;i<=n+m;i++){
		if(cnt[i]){
			cout<<i<<" "<<cnt[i]<<endl;
		}
	}
	return 0;
}