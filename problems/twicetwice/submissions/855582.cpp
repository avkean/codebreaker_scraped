#include <bits/stdc++.h>
using namespace std;
int main(){
    long long n, k; cin >> n >> k;
    long long kms = k+1;
    vector<long long> v(n);
    long long ans = n;
    for(int c=0; c<n; c++){
        cin >> v[c];
    }
    long long L = 0;

	for(long long R = 1; R < n; R++){
		while(L < R && v[R] - v[L] >= k){
			ans = min(ans, R - L);
			L++;
		}
	}
    cout << ans;
}