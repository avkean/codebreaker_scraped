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

	
	int n,k;cin>>n>>k;
	int a;
	vector<int> v1(n,0),v2(n,0);
	for(int i=0;i<n;i++)for(int j=0;j<3;j++){
		cin>>a;
		v1[i]+=a;
		v2[i]+=a;
	}
	sort(v1.begin(),v1.end(),greater<>());
	int t=v1[k-1];

	for(int i=0;i<n;i++){
		if(v2[i]+300>=t)cout<<"Yes"<<"\n";
		else{cout<<"No"<<"\n";}
	}
	
	
	
	
	
	
	return 0;
}
