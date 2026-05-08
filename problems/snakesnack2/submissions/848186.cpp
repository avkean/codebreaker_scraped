#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define eb emplace_back
#define fi first
#define se second
#define tup pair<int, pii>

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n,k;
    cin>>n>>k;
    string str;
    cin>>str;
    vector<bool> x(k, 0);
    vi v0;
    rep(i,0,k-1) {
		if(str[i]=='0') v0.pb(i);
		else x[i] = 1;
	}
	int need = accumulate(x.begin(), x.end(), 0);
	vector<vector<bool>> v(n, vector<bool>(k));
	rep(i,0,n-1) {
		rep(j,0,k-1) {
			char c;cin>>c;
			v[i][j] = (c=='1');
		}
	}
	
	int ans = 0, id=0;
	while(id<n) {
		//cout << p.fi << ' ' << p.se << "\n";
		bool bad = 0;
		rep(i,0,k-1) if(!x[i] && v[id][i]) bad=1;
		if(bad) { id++; continue; }
		int l=id, covered=0;
		vi freq(k, 0);
		while(id<n) {
			bool bad = 0;
			rep(i,0,k-1) if(!x[i] && v[id][i]) bad=1;
			if(bad) break;
			id++;
		}
		int r = id-1;
		if(need == 0) { ans += (r-l+1)*(r-l+2)>>1; continue; }
		
		int l1 = l, r1 = l;
		while(l1<=r) {
			while(r1<=r && covered < need) {
				rep(i,0,k-1) {
					if(v[r1][i]) {
						freq[i]++;
						if(freq[i]==1) covered++;
					}
				}
				r1++;
			}
			
			if(covered == need) ans+=r-r1+2;
			
			rep(i,0,k-1) {
				if(v[l1][i]) {
					freq[i]--;
					if(freq[i]==0) covered--;
				}
			}
			l1++;
		}
	}
	cout << ans;
    return 0;
}