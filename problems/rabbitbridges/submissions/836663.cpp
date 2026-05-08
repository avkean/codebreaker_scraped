//Segment Tree is a State of Mind
#include <bits/stdc++.h>
using namespace std;
#define debug(x) cerr<<#x<<" is "<<x<<endl;
#define debugp(x,y) cerr<<#x<<' '<<#y<<" is "<<x<<' '<<y<<endl;
#define debugl(x) cerr<<#x<<" is ";for(auto p:x)cerr<<p<<" ";cerr<<endl;
#define debugpl(x) cerr<<#x<<" is ";for(auto p:x)cerr<<p.first<<" "<<p.second<<" , ";cerr<<endl;

#define int long long
typedef vector<int> vi;
typedef pair<int,int> pii;
typedef pair<int,pii> ipii;
#define pb push_back
#define fi first
#define se second
#define sz(x) (int)(x).size()
#define rdint(x,y) rnd()%(y-x+1)+x

const int inf=4e18+5;
const int mod=1e9+7;
const int mod2=998244353;
const int mod3=1e9+9;
const int maxn=2e5+5;

unordered_map<int,int> p[maxn];

int fs(int x,int l){
	if(l==0)return 1;
	if(p[l].find(x)==p[l].end())return x;
	if(p[l][x]==x)return x;
	p[l][x]=fs(p[l][x],l);
	return p[l][x];
}

void ms(int x,int y,int l){
	p[l][fs(x,l)]=fs(y,l);
}

bool ss(int x,int y,int l){
	return fs(x,l)==fs(y,l);
}

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n,q;cin>>n>>q;
	while(q--){
		int x,y;cin>>x>>y;
		int l=0,h=maxn;
		while(l<h-1){
			int m=(l+h)/2;
			if(ss(x,y,m))l=m;
			else h=m;
		}
		cout<<l+1<<'\n';
		ms(x,y,l+1);
	}
}
