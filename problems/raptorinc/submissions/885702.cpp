#include <bits/stdc++.h>
using namespace std;
#define ll long long
int main(){
	ll n, x;
	cin >> n >> x;
	
	ll sum = 0;
	for (ll i = 0; i < n; ++i){
		ll num;
		cin >> num;
		sum += num;
		if (sum > x){
			cout << "No\n";
			return 0;
		}
	}
	cout << "Yes\n";
}