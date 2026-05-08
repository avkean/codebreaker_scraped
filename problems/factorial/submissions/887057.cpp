#include <bits/stdc++.h>
using namespace std;
long long fact[100005];
const int MOD = 1000000007;
int main() {
	// your code goes here
	fact[1] = 1;
	for(int i = 2; i <= 100000; i++)
	{
	    fact[i] = (fact[i-1] * i) % MOD;
	}
	
	int q;
	cin>>q;
	while(q--)
	{
	    int n;
	    cin>>n;
	    cout<<fact[n]<<endl;
	}
}
