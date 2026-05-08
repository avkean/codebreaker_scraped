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

bool com(pair<int,int> a,pair<int,int> b){
	return a.first+a.second>b.first+b.second;
}


int32_t main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);


	int n;cin>>n;
	
	vector<pair<int,int>> v;
	for(int i=0;i<n;i++){
		int m,n;cin>>m>>n;
		v.pb({m,n});
	}
	
	sort(v.begin(),v.end(),com);
	int res=0;
	for(int i=0;i<n;i++){
		if(i%2==0){
			res+=v[i].first;
		}else{
			res-=v[i].second;
		}
	}
	
	cout<<res;
		
	
		
	
	
	
		
	
	return 0;
}
