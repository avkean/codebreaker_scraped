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
const int maxn=1e6+5;

int n,s,k;
pii a[maxn];
int p[maxn][24];

#define mp make_pair

void dcmp(){
	for(int k=1;k<24;k++){
		for(int i=1;i<n;i++){
			p[i][k]=p[p[i][k-1]][k-1];
		}
	}
}

int kpar(int x,int k){
	int cs=0,cx=x;
	for(int i=0;i<24;i++){
		if((1<<i)&k){
			cx=p[cx][i];
		}
	}
	return cx;
}

void fpar(int x){
	int up=upper_bound(a,a+n+2,mp(a[x].fi+k,inf))-a;
	int np=upper_bound(a,a+n+2,mp(a[up].fi+k,inf))-a-1;
	p[x][0]=np;
}

signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);
	cin>>n>>s>>k;
	int td[n];
	td[n-1]=0;
	for(int i=0;i<n-1;i++)cin>>td[i];
	int cd=0,cv=0;
	a[0]={-inf,0};
	a[n+1]={inf,0};
	for(int i=0;i<n;i++){
		int x;cin>>x;
		a[i+1].fi=cd;
		cd+=td[i];
		cv+=x;
		a[i+1].se=cv;
	}
	for(int i=1;i<=n;i++){
		fpar(i);
		//debug(p[i][0]);
		//debug(a[i].se)
	}
	dcmp();
	int m=0,in=0;
	for(int i=1;i<=n;i++){
		int e=kpar(i,s-1);
		//debug(e)
		if(e==0)e=n+1;
		int pl=lower_bound(a,a+n+2,mp(a[i].fi-k,0LL))-a;
		int pr=upper_bound(a,a+n+2,mp(a[e].fi+k,inf))-a-1;
		pr=min(pr,n);
		int ca=a[pr].se-a[pl-1].se;
		//debugp(pl,pr)debugp(a[pr].se,a[pl-1].se);debug(ca)
		if(ca>m){
			m=ca;
			in=i;
		}
	}
	
	vi ans={in};
	for(int i=1;i<s;i++){
		in=p[in][0];
		if(in==n+1)break;
		ans.pb(in);
	}
	
	cout<<sz(ans)<<'\n';
	for(int i:ans)cout<<i<<' ';
	cout<<'\n';
		
}
