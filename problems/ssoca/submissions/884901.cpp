#include <bits/stdc++.h>
#define int long long
using namespace std;
int a[200005];
long long pref[200005];
int n,q;
long long f(long long x)
{
    int cycles = x/n;
    int remain = x%n;
    return(pref[n]*cycles + pref[remain]);
}
signed main() {
	// your code goes here
    cin>>n>>q;
    for(int i = 1; i <= n; i++) cin>>a[i];
    pref[0] = 0;
    for(int i = 1; i <= n; i++) pref[i] = pref[i-1] + a[i];
    for(int i = 0; i < q; i++)
    {
        int l,r;
        cin>>l>>r;
        l++;
        r++;
        cout<<f(r)-f(l-1)<<endl;
    }
}
