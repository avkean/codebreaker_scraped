#include <bits/stdc++.h>
using namespace std;
#define int long long
int x,y, n;
int A[5005];
int solve(int l, int r, int h){ // h is the number of operations already performed on the range [l, r]
	if(l > r)return 0;
	int mn = 1e9, mi;
	for(int i=l;i<=r;i++){ // find minimum
		if(mn > A[i]){
			mn= A[i];
			mi = i;
		}
	}
	return min((r-l+1)*y, solve(l,mi-1,mn) + solve(mi+1, r, mn) + (mn-h)*x);
}
signed main() {
	// your code goes here
    cin>>n>>x>>y;
    for(int i = 0; i < n; i++) cin>>A[i];
    cout<<solve(0, n-1, 0);
}
