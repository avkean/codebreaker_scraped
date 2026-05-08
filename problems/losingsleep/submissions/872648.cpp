#include <bits/stdc++.h>
using namespace std;
#define int long long
int n;
signed main() {
	// your code goes here
    cin>>n;
    int ans = 1e18;
    for(int b = 0; b <= 60; b++)
    {
        int a = n / (1LL<<b);
        int c = n - a*(1LL<<b);
        ans = min(ans, b + a + c);
    }
    cout<<ans;
}
