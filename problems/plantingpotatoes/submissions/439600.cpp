#include <bits/stdc++.h>
using namespace std;

#define int long long 
typedef pair<int,int>pii;
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;

void solve(){
	int n,m,k;
	cin >> n >> m >> k;
	
	char arr[n+5];
	for(int x=1;x<=n;x++){
		cin >> arr[x];
	}
	
	int prefix[n+5];
	memset(prefix,0,sizeof(prefix));
	for(int x=1;x<=n;x++){
		prefix[x]=prefix[x-1]+(arr[x]=='x');
	}
	//show4(prefix,prefix);
	
	int ans=0;
	for(int x=1;x<=n;x++){
		int left=prefix[n]-prefix[x-1];
		if(left>=k){
			int l=x;
			int r=n;
			int best=x-1;
			int mid;
			while(l<=r){
				mid=(l+r)/2;
				if(prefix[mid]-prefix[x-1]<=k){
					best=mid;
					l=mid+1;
				}
				else r=mid-1;	
			}
			ans=max(ans,min(best-x+1,n*m-(x-1)));
		}
		else{
			int take=k;
			take-=left;
			int len=n+1-x;
			int multi=take/prefix[n];
			take%=prefix[n];
			len+=multi*n;
			
			int l=1;
			int r=n;
			int best=0;
			int mid;
			while(l<=r){
				mid=(l+r)/2;
				if(prefix[mid]<=take){
					best=max(best,mid);
					l=mid+1;
				}
				else{
					r=mid-1;
				}
			}
			len+=best;
			ans=max(ans,min(len,n*m-(x-1)));
		}
	}
	cout << ans;
}

int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;
	while(t--){
		solve();
	}
}