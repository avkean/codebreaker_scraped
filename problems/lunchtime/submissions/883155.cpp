#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pii pair<int,int>
int n,a[1005];
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n;
	for (int i = 1; i <= n; i++){
		cin >> a[i];
	}
	int res = 0;
	for (int i = 1; i <= n; i++){
		int flag = 1;
		for (int j = i+1; j <= n; j++){
			if (a[j] < a[i]){
				flag = 0;
				break;
			}
		}
		res += flag;
	}
	cout << res;
}
