#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
int n,k,a[2000005];
map<int,int> m;
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n >> k;
	for (int i = 1; i <= n; i++){
		cin >> a[i];
		m[a[i]]++;
	}
	int res = 0;
	for(auto& i: m){
		res += min(i.second,m[k-i.first]);
	}
	cout << res/2;
}
