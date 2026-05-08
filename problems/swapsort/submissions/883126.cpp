#include <bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define fi first
#define se second
#define pii pair<int,int>
int n,q,a[500005], b[500005],l,r;
unordered_map<int,int> m;
signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	cin >> n;
	for (int i = 1; i <= n; i++){
		cin >> a[i];
		b[i] = a[i];
	}
	sort(b+1,b+n+1);
	int c = 0;
	for (int i = 1; i <= n; i++){
		m[b[i]] = i;
		if (b[i] == a[i]){
			c++;
		}
	}
	cin >> q;
	int res = 0;
	while(q--){
		cin >> l >> r;
		c -= (m[a[l]] == l);
		c -= (m[a[r]] == r);
		c += (m[a[l]] == r);
		c += (m[a[r]] == l);
		swap(a[l],a[r]);
		res += (c==n);
	}	
	cout << res << endl;
	for (int i = 1; i <= n; i++){
		cout << a[i] << " ";
	}
}