#include <bits/stdc++.h>
using namespace std;
 
 
#define f first
#define s second
#define pb push_back
#define pf push_front
#define mp make_pair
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
//11.47
	
	int cnt=0;
	int n;cin>>n;
	vector<int> a(n),b(n);
	for(int i=0;i<n;i++)cin>>a[i];
	for(int i=0;i<n;i++)cin>>b[i];

	for(int i=0;i<n;i++)for(int j=i+1;j<n;j++){
		for(int u=0;u<n;u++)for(int v=u+1;v<n;v++){
			if(a[i]==b[u]&&a[j]==b[v])cnt++;
		}
	}

	cout<<cnt;
	
	
	
		
	
	return 0;
}
