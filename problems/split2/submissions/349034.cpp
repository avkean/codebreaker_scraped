#include <bits/stdc++.h>
using namespace std;

#define pb push_back

int n;
vector<int> vect, c;

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int a, b;
	cin>>n;
	vect.resize(n);
	c.resize(n, 0);
	for (int i=0; i<n; ++i)cin>>vect[i];
	for (int i=1; i<n; ++i){
		cin>>a>>b;--a;--b;
		++c[a];
		++c[b];
	}
	int ans=INT_MAX;
	for (int i=0; i<n; ++i)if (c[i]<=2)ans=min(ans, vect[i]);
	cout<<ans;
}