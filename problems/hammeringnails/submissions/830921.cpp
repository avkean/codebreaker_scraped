#include <bits/stdc++.h>
using namespace std;
 
 
#define f first
#define s second
#define pb push_back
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

int n;
int ft[101];

int qry(int p){
	int sum=0;
	for(;p;p-=(p&-p))sum+=ft[p];
	return sum;
}

void upd(int p,int v){
	for(;p<=100;p+=(p&-p))ft[p]+=v;
}
		

int32_t main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	
	
	int n;cin>>n;
	vector<int> v(n,0),dv(n-1,0);
	for(int i=0;i<n;i++)cin>>v[i];
	for(int i=0;i<n-1;i++)dv[i]=v[i+1]-v[i];
	
	int res=0,temp=v[0];
	
	for(int i=0;i<n-1;i++){
		res+=abs(dv[i]);
		//cout<<abs(dv[i]);
		if(dv[i]<0)temp+=dv[i];
	}
	res+=abs(temp);
	cout<<res;
	
	
	
	return 0;
}
