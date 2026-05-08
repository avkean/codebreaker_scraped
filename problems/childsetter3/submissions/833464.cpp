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


	int n,m,k;cin>>n>>m>>k;
	
	vector<int> a(n);
	unordered_map<int,int> freq;
	int l=0,res=0,cnt=0;
	for(int i=0;i<n;i++)cin>>a[i];
	for(int i=0;i<n;i++){
		freq[a[i]]++;
		if(freq[a[i]]==1)cnt++;
		
		while(l<=i && (cnt>m||freq[a[l]]>1)){
			if(freq[a[l]]==1)cnt--;
			freq[a[l]]--;
			l++;
		}
		
		if(cnt>=m)res+= max(0ll,min(i+1,k)-(i-l+1)+1);
		
	}
	
	cout<<res;
		
	
	
	
	
	
	
	
	
	
	
	return 0;
}
