// Super Idol的笑容
//    都没你的甜
//  八月正午的阳光
//    都没你耀眼
//  热爱105°C的你
// 滴滴清纯的蒸馏水

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define ll long long
#define ii pair<ll,ll>
#define iii pair<ii,ll>
#define fi first
#define se second
#define endl '\n'
#define debug(x) cout << #x << ": " << x << endl

#define pub push_back
#define pob pop_back
#define puf push_front
#define pof pop_front
#define lb lower_bound
#define ub upper_bound

#define rep(x,start,end) for(int x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

int n,a,b;
ii arr[100005];
bool vis[100005];
vector<ii> v1,v2;
set<iii> s1,s2;

int cnt[100005];

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin.exceptions(ios::badbit | ios::failbit);
	
	cin>>n>>a>>b;
	rep(x,1,n+1) cin>>arr[x].fi>>arr[x].se;
	rep(x,1,n+1) arr[x]=ii(arr[x].fi+arr[x].se,arr[x].fi-arr[x].se);
	
	int d=max(abs(arr[a].fi-arr[b].fi),abs(arr[a].se-arr[b].se));
	
	rep(x,1,n+1){
		s1.insert({{arr[x].fi,arr[x].se},x});
		s2.insert({{arr[x].se,arr[x].fi},x});
		
		v1.pub({arr[x].fi,arr[x].se});
		v2.pub({arr[x].se,arr[x].fi});
	}
	
	sort(all(v1)); sort(all(v2));
	rep(x,1,n+1){
		cnt[x]+=ub(all(v1),ii(arr[x].fi-d,arr[x].se+d))-lb(all(v1),ii(arr[x].fi-d,arr[x].se-d));
		cnt[x]+=ub(all(v1),ii(arr[x].fi+d,arr[x].se+d))-lb(all(v1),ii(arr[x].fi+d,arr[x].se-d));
		
		cnt[x]+=ub(all(v2),ii(arr[x].se-d,arr[x].fi+(d-1)))-lb(all(v2),ii(arr[x].se-d,arr[x].fi-(d-1)));
		cnt[x]+=ub(all(v2),ii(arr[x].se+d,arr[x].fi+(d-1)))-lb(all(v2),ii(arr[x].se+d,arr[x].fi-(d-1)));
	}
	
	vector<int> stk={a,b};
	vis[a]=vis[b]=true;
	
	while (!stk.empty()){
		a=stk.back(); stk.pob();
		
		set<iii>::iterator it;
		while ((it=s1.lb(iii(ii(arr[a].fi-d,arr[a].se-d),-1)))!=s1.end() && (*it).fi<=ii(arr[a].fi-d,arr[a].se+d)){
			if (!vis[(*it).se]){
				vis[(*it).se]=true;
				stk.pub((*it).se);
			}
			s1.erase(it);
		}
		while ((it=s1.lb(iii(ii(arr[a].fi+d,arr[a].se-d),-1)))!=s1.end() && (*it).fi<=ii(arr[a].fi+d,arr[a].se+d)){
			if (!vis[(*it).se]){
				vis[(*it).se]=true;
				stk.pub((*it).se);
			}
			s1.erase(it);
		}
		while ((it=s2.lb(iii(ii(arr[a].se-d,arr[a].fi-d),-1)))!=s2.end() && (*it).fi<=ii(arr[a].se-d,arr[a].fi+d)){
			if (!vis[(*it).se]){
				vis[(*it).se]=true;
				stk.pub((*it).se);
			}
			s2.erase(it);
		}
		while ((it=s2.lb(iii(ii(arr[a].se+d,arr[a].fi-d),-1)))!=s2.end() && (*it).fi<=ii(arr[a].se+d,arr[a].fi+d)){
			if (!vis[(*it).se]){
				vis[(*it).se]=true;
				stk.pub((*it).se);
			}
			s2.erase(it);
		}
	}
	
	int ans=0;
	rep(x,1,n+1) if (vis[x]) ans+=cnt[x];
	
	cout<<ans/2<<endl;
}
