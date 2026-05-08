#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define MAXN (1000005)
int main() {
	ios_base::sync_with_stdio(false);cin.tie(0);
	ll N,K,Q;
	cin>>N>>K>>Q;
	ll arr[N];
	for(ll i = 0;i < N;i++){
		cin>>arr[i];
	}
	vector<ll> v[N];
	ll ans = 1e18;
	for(ll i = 0;i < N;i++){
		ll X = arr[i];
		ll cnt = 0;
		for(ll j = 0;j < N;j++){
			if(arr[j] < X){
				cnt++;
				continue;
			}else{
				v[cnt].push_back(arr[j]);
			}
		}
		for(ll j = 0;j < N;j++){
			sort(v[j].begin(),v[j].end());
		}
		vector<ll> total;
		for(ll j = 0;j < N;j++){
			for(ll w = 0;w < ll(v[j].size()) - K + 1ll;w++){
				total.push_back(v[j][w]);
			}
		}
		sort(total.begin(),total.end());
		if(total.size() >= Q){
			ans = min(ans,total[Q - 1] - X);
		}
		for(ll j = 0;j < N;j++){
			v[j].clear();
		}
	}
	cout<<ans<<'\n';
}