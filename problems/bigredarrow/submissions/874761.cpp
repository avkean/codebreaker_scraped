#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl "\n"

int32_t main(){
	int n,q; cin>>n>>q;
	vector<int> a(n);
	for (int i = 0; i < n; i++)
	{
		cin>>a[i];
	}
	int cPos = 0;
	while(q--){
		int d; cin>>d;
		cPos = (cPos + d) % n;
		cPos = (cPos + n) % n;
		cout << a[cPos] << endl;
	}
}
