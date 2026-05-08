#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
	ll t; cin>>t;
	while (t--){
		ll n; cin>>n;
		ll arr[n+1];
        ll pfx[n+1];
        pfx[0] = 0;
		for (ll i = 1; i<=n; i++) cin>>arr[i];
        for (ll i = 1; i<=n; i++) pfx[i] = arr[i]+pfx[i-1];
		ll aura = 0;
        ll left = 1;
        ll right = n;
        char brr[n+1];
        for (ll i = 1; i<=n; i++) cin>>brr[i];
        while (left < right){
            if (brr[left] == 'L' and brr[right] == 'R'){
                aura += pfx[right]-pfx[left-1];
                left++;
                right--;
            }
            else if (brr[left] == 'R') left++;
            else if (brr[right] == 'L') right--;
        }
        cout<<aura<<"\n";
	}
}