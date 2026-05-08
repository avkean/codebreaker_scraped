#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define f first
#define s second
#define pb push_back
#define eb emplace_back

bool dbg = false;
int n, a, ans, k;
const int mxn = 2e5 + 10;
vector<int> v[mxn];
int abss(int x){
	if(x<0)return -x;
	return x;
}

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin >> n >> k;
	if(k >= n){
		cout << 0;
		return 0;
	}
	
	for(int i=0;i<n;i++){
		cin >> a;
		a = abss(a);
		int t = i%k;
		v[t].pb(a);
	}

	for(int i=0;i<k;i++){
		int siz = v[i].size();
		sort(v[i].begin(), v[i].end());

		int ind = (siz-1)/2;
		int tmp = v[i][ind];

		for(int j:v[i])ans+=abs(tmp-j);
	}
	cout << ans;
}
