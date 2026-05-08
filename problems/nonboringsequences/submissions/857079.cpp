#include <bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/../bits/stdc++.h>
#define pii pair<int,int>
#define ll long long
using namespace std;

const int MAX=2e5+5;
const int INF=1<<30;

struct ST{
	int s,e,m,d;
	ST *l,*r;
	int v=0,p=0;
	ST(int s,int e):s(s),e(e),m((s+e)/2),d(e-s+1){
		if (d==1) return;
		l=new ST(s,m);
		r=new ST(m+1,e);
	}
	void up(){
		v=min(l->v,r->v);
	}
	void apl(int a){
		p+=a,v+=a;
	}
	void down(){
		if (d>1) l->apl(p),r->apl(p);
		p=0;
	}
	int qry(int x,int y){
		if (y<x||y<s||x>e) return INF;
		if (x<=s&&y>=e) return v;
		down();
		return min(l->qry(x,y),r->qry(x,y));
	}
	void upd(int x,int y,int a){
		if (y<x||y<s||x>e) return;
		if (x<=s&&y>=e) return apl(a);
		down();
		l->upd(x,y,a),r->upd(x,y,a);
		up();
	}
};

int TC;
int N;
int A[MAX];
vector<int> disc;
int lst[MAX];
int nxt[MAX];

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>TC;
	while (TC--){
		cin>>N;
		disc.clear();
		fill_n(lst,N,N);
		for (int i=0;i<N;i++) cin>>A[i],disc.push_back(A[i]);
		sort(disc.begin(),disc.end());
		for (int i=0;i<N;i++) A[i]=lower_bound(disc.begin(),disc.end(),A[i])-disc.begin();
		bool ans=1;
		auto st=new ST(0,N-1);
		for (int i=N-1;i>=0;i--){
			nxt[i]=lst[A[i]],lst[A[i]]=i;
			if (nxt[i]<N) st->upd(nxt[i],nxt[nxt[i]]-1,-1);
			st->upd(i,nxt[i]-1,1);
			if (st->qry(i,N-1)==0) ans=0;
		}
		cout<<(ans?"non-":"")<<"boring\n";
		
	}
}
