#include <bits/stdc++.h>
using namespace std;
#define all(x) (x).begin(), (x).end()
#define sz(x) ((int) x.size())
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x, y) cerr << #x << " is " << x << ", " << #y << " is " << y << endl;
typedef long long lint;
typedef pair<lint, lint> ii;

lint arr[1000005];

signed main(){
	ios_base::sync_with_stdio(false); cin.tie(0);
	
	int n; cin >> n;
	for(int i = 0;i < n;i++) cin >> arr[i];
	
	int a = 0;
	for(int i = 0;i < n;i++){
		if((i^n)&1) continue;
		if(arr[i] > 0) a ^= arr[i];
	}
	
	if(a) cout << "Errorgorn";
	else cout << "Oolimry";
}

