#include <bits/stdc++.h>
using namespace std;
 
 
#define f first
#define s second
#define pb push_back
#define pf push_front
#define mp make_pair
#define lb lower_bound
#define ub upper_bound
#define imax INT_MAX
#define llmax LLONG_MAX
#define int long long
#define ld long double
#define pq priority_queue
#define inf 1e18
//#define MOD 1000000007
#define maxn 1000005
#define all(v) v.begin,v.end()

const long long INF=1e18;
const int MAXN = 300005;

 
typedef long long ll;

int m[MAXN];
int freq[MAXN];

int32_t main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);


	int n,q,t,c,x;cin>>n>>q;
	//map<int,int> m,freq;

	for(int i=1;i<=n;i++){m[i]=i;freq[i]=1;}
	while(q--){
		cin>>t;
		
		if(t==1){
			cin>>x>>c;
			int temp=m[x];
			
			if(temp==c)continue;
			int l=x,r=x;
			while(l>1&&m[l-1]==temp){
				l--;
			}
			while(r<n&&m[r+1]==temp){
				r++;
			}
			int cnt=r-l+1;
			
			freq[temp]-=cnt;
			freq[c]+=cnt;
			
			for(int k=l;k<=r;k++){
				m[k]=c;
			}
			
		}else{
			cin>>c;
			cout<<freq[c]<<"\n";
		}
	}
			
				
		
	
	
	
	
	
	return 0;
}
