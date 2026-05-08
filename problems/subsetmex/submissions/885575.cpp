#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef vector<int> vi;
#define sz(x) (int)(x).size()
#define debug(x) cerr<<#x<<" is "<<x<<endl;
#define pb push_back

const int maxn=5e3+5;
const int mod=998244353;
const int inf=4e18+5;

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int t;cin>>t;
	while(t--){
		int n;cin>>n;
		int a[n+1];
		for(int i=0;i<n;i++)cin>>a[i];
		a[n]=0;
		int cc=1;
		for(int i=n-1;i>=0;i--){
			int x=max(cc-a[i],0LL);
			cc+=x;
			//debug(cc)
		}
		cout<<cc<<'\n';
	}
}
