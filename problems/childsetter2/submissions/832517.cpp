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
const int MAXN = 1000005; 

 
typedef long long ll;




int32_t main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);


	int n,m;cin>>n>>m;
	int t=m,tot=0;
	vector<int> a(n);
	for(int i=0;i<n;i++)cin>>a[i];
	sort(a.begin(),a.end());
	for(int i=0;i<n;i++){
		if(t>=a[i]){
			tot+=a[i]+1;
			t-=a[i];
		}
		if(t<0)break;
	}
	
	if(t>0)tot+=t;
	cout<<tot;
	
	
		
	
		
	
	
	
		
	
	return 0;
}
