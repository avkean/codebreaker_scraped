#include<bits/stdc++.h>
using namespace std;
 
typedef long long ll;

#define fi first
#define se second
#define pii pair<int,int>
#define pll pair<long long,long long>
#define pb push_back
#define debug(x) cerr<<#x<<"="<<x<<endl
#define pq priority_queue
#define inf 1ll<<60
#define rep(i,a,b) for (ll i=a;i<(b);i++)
#define MP make_pair
#define SZ(x) (int(x.size()))
#define mod 1000000007
#define ALL(x) x.begin(),x.end()
#define endl "\n"
void inc(ll &a,ll b) {a=(a+b)%mod;}
void dec(ll &a,ll b) {a=(a-b+mod)%mod;}
int lowbit(ll x) {return x&(-x);}


const ll SQRT=155;
const ll maxn = 33333;
vector<pair<ll,pll>>alist[SQRT][maxn];
ll dis[SQRT][maxn];
priority_queue<pair<ll,pll>,vector<pair<ll,pll>>,greater<pair<ll,pll>>>s;

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	ll n,m,st,ed;
	cin>>n>>m;
	rep(i,1,m+1){
		ll b,p;cin>>b>>p;
		if(i==1)st=b;
		if(i==2)ed=b;
		if(p>=SQRT){//create (pos) vertex
			ll cnt=0;
			for(ll j=b+p;j<n;j+=p){
				cnt++;
				alist[0][b].pb(MP(0ll,MP(j,cnt))); //power,building,weight
			}
			cnt=0;
			for(ll j=b-p;j>=0;j-=p){
				cnt++;
				alist[0][b].pb(MP(0ll,MP(j,cnt)));
			}
	
		}else{// create (pos,pow) nodes
			alist[0][b].pb(MP(p,MP(b,0)));
		}
	}
	memset(dis,63,sizeof dis);
	dis[0][st]=0;
	s.push(MP(0ll,MP(0ll,st)));//dist,power,building
	while(!s.empty()){
		auto u=s.top();
		s.pop();
		//if(u.fi!=dis[u.se.fi][u.se.se])continue;
		if(u.se.se==ed){
			cout<<u.fi<<endl;
			return 0;
		}
		if(u.se.fi==0){//(pos) node, standard dijkstra
			for(auto x:alist[0][u.se.se]){
				if(dis[x.fi][x.se.fi]>dis[0][u.se.se]+x.se.se){
					dis[x.fi][x.se.fi]=dis[0][u.se.se]+x.se.se;
					s.push(MP(dis[x.fi][x.se.fi],MP(x.fi,x.se.fi)));
				}
			}
		}else{//(pos,pow), connect to (pos-pow,pow),(pos+pow,pow)
			if(u.se.se-u.se.fi>=0){
				if(dis[u.se.fi][u.se.se-u.se.fi]>dis[u.se.fi][u.se.se]+1){
					dis[u.se.fi][u.se.se-u.se.fi]=dis[u.se.fi][u.se.se]+1;
					s.push(MP(dis[u.se.fi][u.se.se-u.se.fi],MP(u.se.fi,u.se.se-u.se.fi)));
				}
			}
			if(u.se.se+u.se.fi<n){
				if(dis[u.se.fi][u.se.se+u.se.fi]>dis[u.se.fi][u.se.se]+1){
					dis[u.se.fi][u.se.se+u.se.fi]=dis[u.se.fi][u.se.se]+1;
					s.push(MP(dis[u.se.fi][u.se.se+u.se.fi],MP(u.se.fi,u.se.se+u.se.fi)));
				}
			}
			if(dis[0][u.se.se]>dis[u.se.fi][u.se.se]){
				dis[0][u.se.se]=dis[u.se.fi][u.se.se];
				s.push(MP(dis[0][u.se.se],MP(0ll,u.se.se)));
			}
		}
	}
	cout<<-1;
	return 0;
}
/*
5 3
0 2
1 1
4 1
*/
