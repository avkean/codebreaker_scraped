#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pii pair<int,int>
int n,l,a[200005];
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n >> l;
	int x = 1, t = 0;
	for (int i = 1; i <= n; i++){
		cin >> a[i];
		t += a[i]-1;
	}
	for (int i = 1; i <= n; i++){
		if (x >= l){
			break;
		}
		if (a[i] == 1){
			x+=2;
		}
		else{
			t--;
			x+=3;
		}
	}
	if (t){
		cout << "No";
	}
	else{
		cout << "Yes";
	}
}
