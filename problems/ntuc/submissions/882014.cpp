#include <bits/stdc++.h>
using namespace std;
#define int long long
pair<int,int> a[100005];
signed main() {
	// your code goes here
    int n,k;
    cin>>n>>k;
    for(int i = 0; i < n; i++) cin>>a[i].second;
    for(int i = 0; i < n; i++) cin>>a[i].first;
    
    sort(a, a+n);
    long long ans = 0;
    int i = 0;
    while(k > 0 && i < n)
    {
        int num = min(a[i].second, k);
        if(num == -1) num = k;
        ans += (1LL*a[i].first) * num;
        k -= num;
        i++;
    }
    cout<<ans;
}
