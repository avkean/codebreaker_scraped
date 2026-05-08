#include <bits/stdc++.h>
using namespace std;
long long a[200005];
long long power(long long base, long long exp, long long n) {
    long long res = 1;
    base %= n;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res*base) % n ;
        base = (base*base) % n;
        exp /= 2;
    }
    return res;
}
const int MOD = 1000000007;
int main() {
	// your code goes here
    int n;
    long long t;
    cin>>n>>t;
    for(int i = 0; i < n; i++) cin>>a[i];
    long long ans = 0;
    for(int i = 0; i < n; i++)
    {
        ans = (ans+ power(a[i], t, MOD)) % MOD;
    }
    cout<<ans;
}
