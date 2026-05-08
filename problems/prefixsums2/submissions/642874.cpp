#include <bits/stdc++.h>
using namespace std;
const int MOD = 998'244'353;
int exp(int a, int b) {return (b?1LL*exp(1LL*a*a%MOD,b/2)*(b&1?a:1)%MOD:1);}
int main() {
	int k, h;
	cin >> k >> h;
	int d[k];
	for(int i=0;i<k;i++)
		cin >> d[i];
	int pre[k+1];
	pre[0] = 1;
	for(int i=0;i<k;i++)
		pre[i+1] = pre[i] * d[i];
	int a[pre[k]];
	for(int i=0;i<pre[k];i++)
		cin >> a[i];
	for(int i=0;i<k;i++)
		for(int j=0;j<pre[k];j++)
			if((j/pre[i])%d[i] != d[i]-1)
				(a[j+pre[i]] += a[j]) %= MOD;
	for(int j=0;j<pre[k];j++)
		a[j] = exp(a[j], h);
	for(int i=0;i<k;i++)
		for(int j=pre[k];j--;)
			if((j/pre[i])%d[i] != d[i]-1)
				(a[j+pre[i]] += MOD - a[j]) %= MOD;
	for(int i=0;i<pre[k];i++)
		cout << a[i] << " ";
}