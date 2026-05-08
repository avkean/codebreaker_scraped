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


	int n,l=INT_MAX,r=-1,cnt=0;cin>>n;
	for(int i=0;i<n;i++){
		int a;cin>>a;
		cnt+=a;
		if(a){
			l=min(l,i);
			r=max(r,i);
		}
	}

	cout<<(r-l+1)-cnt;
		
		
	
	
	
		
	
	return 0;
}
