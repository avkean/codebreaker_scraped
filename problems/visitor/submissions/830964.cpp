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
	
	
	int n,d,k;cin>>n>>d>>k;
	
	vector<int> up(n+5,0),v(n+5,0);
	for(int i=0;i<k;i++){
		int l,r;cin>>l>>r;	
		l--;r--;
		l=max(0ll,l-d+1);
		up[l]++;
		up[r+1]--;
	}
	//for(int i=0;i<n;i++)cout<<up[i]<<" ";
	int temp=0;
	for(int i=0;i<n;i++){
		temp+=up[i];
		v[i]+=temp;
	}
	int res=0,ans;
	for(int i=0;i<n;i++){
		if(res<v[i]){
			ans=i;
			res=v[i];
		}
	}
	ans++;
	cout<<ans;
	
	
	return 0;
}
