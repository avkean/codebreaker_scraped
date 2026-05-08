#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;
typedef vector<int> vi;
#define fi first
#define se second
#define debug(x) cerr<<#x<<" is "<<x<<endl;
#define sz(x) (int)(x).size()
#define pb push_back
#define ipii pair<int,pii>

const int maxn=1e5+5;
const int inf=4e18+5;

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n,k;cin>>n>>k;
	vi a,b;
	for(int i=0;i<n/2;i++){
		int x;cin>>x;
		a.pb(x);
	}
	for(int i=n/2;i<n;i++){
		int x;cin>>x;
		b.pb(x);
	}
	vi v;
	for(int m=0;m<(1<<sz(a));m++){
		int s=0;
		for(int i=0;i<sz(a);i++){
			if((1<<i)&m)s+=a[i];
		}
		v.pb(s);
	}
	
	sort(v.begin(),v.end());
	
	int ans=0;
	
	for(int m=0;m<(1<<sz(b));m++){
		int s=0;
		for(int i=0;i<sz(b);i++){
			if((1<<i)&m)s+=b[i];
		}
		int t=upper_bound(v.begin(),v.end(),k-s)-v.begin();
		ans+=t;
	}
	
	cout<<ans<<'\n';
					
}
