#include <bits/stdc++.h>
using namespace std;
#define int long long 
void debug_out() {cerr<<endl;}
template <typename Head, typename... Tail>
void debug_out(Head _H, Tail... _T) {cerr<<" "<<to_string(_H);debug_out(_T...);}
#define debug(...) cerr<<"["<<#__VA_ARGS__<<"]:",debug_out(__VA_ARGS__)
const int MAXN = 1000005;
const int inf=1000000500ll;
const int oo =1000000000000000000ll;
const int MOD = (int)1e9 + 7;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
typedef pair<int,int> pi;
int n;
int X[MAXN], Y[MAXN];
map<int,int> mapx,mapy;
int lazyx,lazyy;
int findmn(map<int,int> & M, int x, int lazy){
	int val=oo;
	auto it=M.lower_bound(x);
	if(it != M.end()){
		val=min(val,it->second+lazy+(it->first-x));
	}
	if(it != M.begin()){
		it=prev(it);
		val=min(val,it->second+lazy+(x-it->first));
	}
	return val;
}
void insert(map<int,int> & M, int x, int val, int lazy){
	auto it=M.lower_bound(x);
	while(it != M.end()){
		int tval=it->second+lazy;
		if(val+(it->first-x)<=tval){
			it=M.erase(it);
		} else {
			break;
		}
	}
	while(it!=M.begin()){
		auto pre=prev(it);
		int tval=pre->second+lazy;
		if(val+(x-pre->first)<=tval){
			it=M.erase(pre);
		} else{
			break;
		}
	}
	if(it!=M.end()){
		int tval=it->second+lazy;
		if(tval+(it->first-x)<=val){
			return;
		}
	}
	if(it!=M.begin()){
		auto pre=prev(it);
		int tval=pre->second+lazy;
		if(tval+(x-pre->first)<=val){
			return;
		}
	}
	M[x]=val-lazy;
}
int32_t main() 
{
	ios_base::sync_with_stdio(0); cin.tie(0);
	cin >> n;
	mapx[0]=0;
	mapy[0]=0;
	for(int i=1;i<=n;i++){
		cin >> X[i] >> Y[i];
	}
	for(int i=1;i<=n;i++){
		int wlazyx=lazyx;
		int wlazyy=lazyy;
		lazyx+=abs(X[i]-X[i-1]);
		lazyy+=abs(Y[i]-Y[i-1]);

		int mny=findmn(mapy,X[i],wlazyy);
		int mnx=findmn(mapx,Y[i],wlazyx);

		insert(mapx,Y[i-1],mny,lazyx);
		insert(mapy,X[i-1],mnx,lazyy);



	}
	int ans=oo;
	for(auto x:mapx){
		ans=min(ans,x.second+lazyx);
	}
	for(auto x:mapy){
		ans=min(ans,x.second+lazyy);
	}
	cout<<ans;
}

