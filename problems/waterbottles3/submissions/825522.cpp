#include <bits/stdc++.h>
using namespace std;
 
 
#define F first
#define S second
#define PB push_back
#define MP make_pair
#define IMAX INT_MAX
#define LLMAX LLONG_MAX
#define int long long
#define ld long double
#define pq priority_queue
#define inf 1e18
//#define MOD 1000000007
#define MAX_N 1000005
#define all(v) v.begin,v.end()

const long long INF=1e18;
const int MAXN = 1000005; 

 
typedef long long ll;
using namespace std;


		
	

int32_t main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);

	
	int n,q,x;cin>>n>>q>>x;
	vector<int> v(n);
	for(int i=0;i<n;i++)cin>>v[i];
	int cur=0;
	for(int i=0;i<n;i++)if(x-v[i]>0)cur+=x-v[i];
	//cout<<cur;
	for(int i=0;i<q;i++){
		int a,b;cin>>a>>b;
		a--;
		//if(v[a]>=x&&b>=x)continue;
		if(v[a]>=x&&b<x)cur+=x-b;
		else if(v[a]<x&&b>=x)cur-=x-v[a];
		else if(v[a]<x&&b<x)cur+=x-b-(x-v[a]);
		v[a]=b;
		
		cout<<cur<<"\n";
	}
	
	
	
	
	return 0;
}
