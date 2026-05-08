#include <bits/stdc++.h>
using namespace std;
typedef long long int ll; 
const ll maxn = 1e5+5;

ll N,C,fd[maxn],res=0;
bool visited[maxn];

vector<pair<ll,ll>> ans;
void dfs(ll mx){
	if(fd[mx]==mx) return;
	ll a = fd[mx];
	ll mx2 = a;
	while(true){
		if(fd[mx]<fd[a] && a<=fd[mx]) break;
		a = fd[a];
		mx2 = max(mx2,a);
	}
	ans.push_back({mx,a});
	swap(fd[mx],fd[a]);
	dfs(mx);
	dfs(mx2);
}

int main(){
	scanf("%lld%lld",&N,&C);
	for(int i=1;i<=N;i++){
		scanf("%lld",&fd[i]);
		res += abs(fd[i]-i);
	}
	for(int i=1;i<=N;i++){
		if(visited[i]) continue;
		ll cur=i,mx=i;
		do{
			visited[cur] = true;
			mx = max(mx,cur);
			cur = fd[cur];
		}while(cur!=i);
		dfs(mx);
	}
	printf("%lld %lld\n",ans.size(),res/2+C*ans.size());
	for (pair<ll,ll> a:ans) printf("%lld %lld\n",a.first,a.second);
}