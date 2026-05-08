#include<bits/stdc++.h>
using namespace std;
#define ll long long

int main(){
	ll n,d,k;
	cin >> n >> d >> k;
	vector<ll> a(n+2, 0);    
	vector<ll> pref(n+2,0);
	vector<pair<ll,ll>> input(k);
	
	for(int i = 0; i < k; i++){
		cin >> input[i].first >> input[i].second;
		a[max(1ll,input[i].first-d+1)] ++;
		a[input[i].second+1] --;
	}
	
    pref[0] = a[0];

	for(int i = 1; i< n+2; i++){
		ll x = pref[i-1] + a[i];
        if(x < 1){
            x = 0;
        }
        pref[i] = x;
        //cout << pref[i] << " ";
	}
    //cout << "\n";
	
	ll curr_max = -1, max_index = -1;
	for(int i = 0; i < n; i++){
		if(pref[i] >  curr_max){
            curr_max = pref[i];
			max_index = i;
            //cout << curr_max << "\n";
		}
	}
	cout << max_index;
}

			
			
	