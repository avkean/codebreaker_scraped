#include <bits/stdc++.h>
using namespace std;
 
#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef pair<int,pii>pi2;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());

void solve(){
	int n;
	cin >> n;
	
	int need[2*n+5];
	int arr[2*n+5];
	for(int x=1;x<=n;x++){
		cin >> need[x];
		need[x+n]=need[x];
	}

	for(int x=1;x<=n;x++){
		cin >> arr[x];
		arr[x+n]=arr[x];
	}
	
	int ans=0;
	for(int bit=30;bit>=0;bit--){
		//show(bit,bit);
		int temp=ans+(1<<bit)-1;
		
		int lft[2*n+5];
		int rgt[2*n+5];
		int val[2*n+5];
		
		for(int x=1;x<=2*n;x++){
			lft[x]=x;
			rgt[x]=x;
			val[x]=arr[x];
		}
		
		bool amos=false;
		for(int x=1;x<=2*n;x++){
			if(temp<need[x]) continue;
			while(1){
				if(lft[x]>1&&(val[x]|temp)>=need[lft[x]-1]){
					val[x]|=val[lft[x]-1];
					int hold=lft[x]-1;
					lft[x]=min(lft[x],lft[hold]);
					rgt[x]=max(rgt[x],rgt[hold]);
				}
				else if(rgt[x]<2*n&&(val[x]|temp)>=need[rgt[x]+1]){
					val[x]|=val[rgt[x]+1];
					int hold=rgt[x]+1;
					lft[x]=min(lft[x],lft[hold]);
					rgt[x]=max(rgt[x],rgt[hold]);
				}
				else break;	
			}
			if(rgt[x]-n>lft[x]-2){
				amos=true;
			}
		}
		
		if(!amos) ans+=1<<bit;
	}
	
	cout << ans;
}
 
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	//freopen("in.txt","r",stdin);
	//freopen("in.txt","w",stdout);
	int t=1;	
	//cin >> t;	
	while(t--){
		solve(); 
	}
}
