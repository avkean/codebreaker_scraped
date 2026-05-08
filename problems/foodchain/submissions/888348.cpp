#include<bits/stdc++.h>
#define int long long
using namespace std;
signed main(){
	size_t a, b, c, d, e;
	cin>>a>>b>>c>>d>>e;
a%=1000000009;
	b%=1000000009;
	c%=1000000009;
	d%=1000000009;
	e%=1000000009;
	a*=b;
	a%=(1000000009);
	a*=c;
	a%=(1000000009);
	a*=d;
	a%=(1000000009);
	a*=e;
	a%=(1000000009);
	cout<<a;
	return 0;
}