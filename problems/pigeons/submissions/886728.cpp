#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n,m; cin >> n >> m;
	int a=0;
	while (m--){
		string x; cin >> x;
		if (x=="LAND") a++;
		else if (x=="LEAVE") a--;
		else a=0;
		if (a>n){
			cout << "PLAN REJECTED";
			return 0;
		}
	}
	cout << "PLAN ACCEPTED";
}
