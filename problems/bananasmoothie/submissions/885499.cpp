#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
	std::ios_base::sync_with_stdio(false);std::cin.tie(NULL);
	ll n,k;
	cin >> n >> k;
	ll arr[n];
	for(ll i=0;i<n;i++) {
		cin >> arr[i];
	}
	sort(arr,arr+n);
	ll a=n/k;
	ll ans=0;
	ll b=a*k;
	for(ll j=n-k;j>=0;j-=k) {
		if(arr[j]>=0) {
			ans+=arr[j];
		}
		else {
			break;
		}
	}
	cout << ans;
}