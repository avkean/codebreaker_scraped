#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pll pair<int, int>
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define endl '\n'
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>

const int mod=1000000007;
bool vis[42][1<<16];
int mem[42][(1<<16)],lim[50];
int n,x,y,z;
int dp(int r, int prv){
	assert(prv < (1<<16));
	if(r == 0)return 1;
	if(vis[r][prv])return mem[r][prv];
	vis[r][prv]=1;
	int p=-1;
	vector<int> cur;
	for(int i=0;i<16;i++){
		if((1<<i) & prv) {
			cur.pb(i-p);
			p=i;
		}
	}
	int sm=0, ok=0;
	reverse(all(cur));
	if(ok) sm=1e9;
	int res=0;
	for(int i=1;i<=10;i++){
		int ok=1, sm=0;
		if(i<=lim[sm]){
			sm+=i;
			for(int j=sz(cur)-1;j>=0;j--){
				if(sm+cur[j] > lim[sm])break;
				if(sm+cur[j] == x+y+z)ok=0;
				sm+=cur[j];
			}
		}
		if(!ok){
			//cout<<"rem is "<<r<<" place i = "<<i<<endl;
			//for(int i=15;i>=0;i--)cout<<!!((1<<i)&prv);cout<<endl;
			continue;
		}
		int nw=(prv << i) & ((1<<16)-1) | (1<<(i-1));
		/*cout<<"rem is "<<r<<" place i = "<<i<<endl;
		for(int i=15;i>=0;i--)cout<<!!((1<<i)&prv);cout<<endl;
		for(int i=15;i>=0;i--)cout<<!!((1<<i)&nw);cout<<endl;*/
		res=(res+dp(r-1, nw))%mod;
	}
	/*cout<<"rem is "<<r<<" prv bm is : ";for(int i=15;i>=0;i--)cout<<!!((1<<i)&prv);
	cout<<endl;
	for(auto it : cur)cout<<it<<" ";
	cout<<endl;
	printf("res is %lld\n", res);*/
	return mem[r][prv]=res;
}
signed main(){
	cin>>n>>x>>y>>z;
	for(int i=0;i<z;i++){
		lim[i]=z;
	}
	for(int i=z;i<z+y;i++){
		lim[i]=z+y;
	}
	for(int i=z+y;i<x+y+z;i++){
		lim[i]=x+y+z;
	}
	int ans=1;
	for(int i=0;i<n;i++)ans=ans*10%mod;
	ans -= dp(n, 0);
	if(ans < 0) ans += mod;
	cout<<ans;
}

