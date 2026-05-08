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
const int maxn=1e5+5;

int p[maxn];

int fs(int x){
	if(p[x]==x)return x;
	p[x]=fs(p[x]);
	return p[x];
}

void ms(int x,int y){
	int px=fs(x),py=fs(y);
	//if(px==py)return;
	p[px]=py;
}

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	int n;cin>>n;
	map<int,int> op;
	for(int i=0;i<=n;i++)p[i]=i;
	vector<pii> a(n+1),b(n+1);
	vector<pii> aa,bb;
	int ax=0,bx=0;
	for(int i=0;i<n;i++){
		cin>>a[i].fi;
		a[i].se=i;
		ax^=a[i].fi;
		
	}
	
	for(int i=0;i<n;i++){
		cin>>b[i].fi;
		b[i].se=i;
		bx^=b[i].fi;
		if(a[i].fi!=b[i].fi){
			aa.pb(a[i]),bb.pb(b[i]);
			if(op.find(a[i].fi)==op.end()){
				op[a[i].fi]=i;
			}else{
				ms(i,op[a[i].fi]);
			}
		}
	}
	
	a[n]={ax,n};
	if(op.find(ax)!=op.end())ms(n,op[ax]);
	b[n]={bx,n};
	aa.pb(a[n]),bb.pb(b[n]);
	sort(aa.begin(),aa.end());
	sort(bb.begin(),bb.end());
	//debugpl(aa)debugpl(bb)
	
	for(int i=0;i<sz(aa);i++){
		if(aa[i].fi!=bb[i].fi){
			cout<<-1<<'\n';
			return 0;
		}
		//debugp(aa[i].se,bb[i].se)
		ms(aa[i].se,bb[i].se);
	}
	//debug(1)
	int ans=0;
	int s[n+1]={0};
	for(int i=0;i<=n;i++){
		s[fs(i)]++;
	}
	for(int i=0;i<=n;i++){
		if(s[i]>1){
			//debug(i)
			if(i!=fs(n))ans+=s[i]+1;
			else ans+=s[i]-1;
		}
	}
	//debug(fs(n));
	cout<<ans<<'\n';
		
}
