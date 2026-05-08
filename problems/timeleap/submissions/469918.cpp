#include <bits/stdc++.h>
using namespace std;
struct stuff{
	int stx,sty,enx,eny;
	long long con,skx;
	stuff(){}
	stuff(int lb, int ub){
		stx=lb;
		enx=ub;
		sty=lb;
		eny=ub;
		con=0;
		skx=ub;
	}
	void comb(stuff a, stuff b){
		stx=max(a.stx,b.stx);
		enx=min(a.enx,b.enx);
		sty=b.mintm(a.mintm(stx));
		eny=b.mintm(a.mintm(enx));
		con=a.con+b.usesk(a.sty);
		if(stx<=enx) skx=min(a.skx,b.skx);
		else if(a.sty==a.eny) skx=a.skx;
		else skx=min(max((long long)a.stx,b.skx),a.skx);
	}
	int mintm(int x){
		if(sty==eny) return sty;
		else if(x<=stx) return sty;
		else if(x>=enx) return eny;
		else{
			assert(enx-stx==eny-sty);
			return sty+x-stx;
		}
	}
	long long usesk(long long x){
		if(x<=skx) return con;
		else return con+x-skx;
	}
};
pair<int,int> arr[300005],arr2[300005];
vector<stuff*> ret;
struct node{
	int s,e,m;
	node *l, *r;
	stuff val,val2;
	node(int S, int E){
		s=S; e=E; m=(s+e)/2;
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
			val.comb(l->val,r->val);
			val2.comb(r->val2,l->val2);
		}
		else{
			val=stuff(arr[s].first,arr[s].second);
			val2=stuff(arr2[s].first,arr2[s].second);
		}/*
		cout << S << ' ' << E << ":\n";
		out(val2);*/
	}
	void update(int S){
		if(s==e){
			val=stuff(arr[s].first,arr[s].second);
			val2=stuff(arr2[s].first,arr2[s].second);
			return;
		}
		if(S<=m) l->update(S);
		else r->update(S);
		val.comb(l->val,r->val);
		val2.comb(r->val2,l->val2);
	}
	void query(int S, int E){
		if(S<=s&&e<=E) ret.push_back(&val);
		else if(E<=m) l->query(S,E);
		else if(S>m) r->query(S,E);
		else l->query(S,m),r->query(m+1,E);
	}
	void query2(int S, int E){
		if(S<=s&&e<=E) ret.push_back(&val2);
		else if(E<=m) l->query2(S,E);
		else if(S>m) r->query2(S,E);
		else r->query2(m+1,E),l->query2(S,m);
	}
} *root;
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n,q;
	cin >> n >> q;
	for(int i=1; i<n; i++){
		int a,b;
		cin >> a >> b;
		arr[i]={a-i,b-i-1};
		arr2[i]={a+i+1,b+i};
	}
	if(n>1) root=new node(1,n-1);
	while(q--){
		int cmd;
		cin >> cmd;
		if(cmd==1){
			int a,b,c;
			cin >> a >> b >> c;
			arr[a]={b-a,c-a-1};
			arr2[a]={b+a+1,c+a};
			root->update(a);
		}
		else{
			int a,b,c,d;
			cin >> a >> b >> c >> d;
			if(a==c){
				cout << max(b-d,0) << '\n';
			}
			else if(a<c){
				b-=a; d-=c;
				ret.clear();
				root->query(a,c-1);
				long long tm=b,ns=0;
				for(int i=0; i<(int)ret.size(); i++){
					ns+=ret[i]->usesk(tm);
					tm=ret[i]->mintm(tm);
				}
				//cout << yay.usesk(b) << ' ' << tm << '\n';
				cout << ns+max(tm-d,0ll) << '\n';
			}
			else{
				b+=a; d+=c;
				ret.clear();
				root->query2(c,a-1);
				long long tm=b,ns=0;
				for(int i=0; i<(int)ret.size(); i++){
					ns+=ret[i]->usesk(tm);
					tm=ret[i]->mintm(tm);
				}
				//cout << yay.usesk(b) << ' ' << tm << '\n';
				cout << ns+max(tm-d,0ll) << '\n';
			}
		}
	}
}