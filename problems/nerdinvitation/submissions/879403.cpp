#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
int n, m, s[1000005], e[1000005];
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n >> m;
	int res = 1;
	for (int i = 1; i <= n; i++){
    	cin >> s[i] >> e[i];
    	if (abs(e[i]-s[i]-m) < abs(e[res]-s[res]-m)){
        	res = i;
    	}
	}
	cout << s[res] << " " << e[res];
}
