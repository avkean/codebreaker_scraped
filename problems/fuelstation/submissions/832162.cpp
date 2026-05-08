#include <bits/stdc++.h>
#define pii pair<int,int>
#define ll long long
using namespace std;

const int MAX=3e5+5;
const int INF=1<<30;

struct ST{
	int s,e,m,d;
	ll v,p;
	ST *l,*r;
	ST(int s,int e,ll A[]):s(s),e(e),m((s+e)>>1),d(e-s+1){
		if (d==1){
			v=A[s],p=0;
			return;
		}
		l=new ST(s,m,A);
		r=new ST(m+1,e,A);
		up();
	}
	void up(){
		v=min(l->v,r->v);
	}
	void apl(ll a){
		v+=a,p+=a;
	}
	void down(){
		l->apl(p),r->apl(p);
		p=0;
	}
	void upd(int x,int y,ll a){
		if (y<s||x>e) return;
		if (x<=s&&y>=e) return apl(a);
		down();
		l->upd(x,y,a),r->upd(x,y,a);
		up();
	}
};

int N,D;
pair<int,pii> P[MAX];
int X[MAX],A[MAX],B[MAX];
ll pre[MAX];

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>N>>D;
	for (int i=0;i<N;i++) cin>>P[i].first>>P[i].second.first>>P[i].second.second;
	sort(P,P+N);
	for (int i=0;i<N;i++) X[i]=P[i].first,A[i]=P[i].second.first,B[i]=P[i].second.second;
	X[N]=D;
	for (int i=0;i<=N;i++) pre[i]=-X[i];
	auto st=new ST(0,N,pre);
	for (int i=0;i<N;i++) P[i]={B[i],{A[i],i}};
	sort(P,P+N);
	ll ans=D;
	for (int i=N-1;i>=0;i--){
		auto [b,pr]=P[i];
		auto [a,x]=pr;
		st->upd(x+1,N,a);
		if (b+st->v>=0) ans=min(ans,-st->v);
	}
	cout<<ans<<'\n';
}
