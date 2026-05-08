#include <bits/stdc++.h>
using namespace std;
struct stuff{
	long long st,en;
	long long turn;
	stuff(){}
	stuff(long long s, long long e){
		st=s; en=e;
		turn=1e16;
	}
	stuff(stuff a, stuff b){
		st=a.st; en=b.en;
		turn=min(a.turn,b.turn);
		if(a.en>=0&&b.st<=0) turn=0;
		else if(a.en<=0&&b.st>=0) turn=min(turn,-a.en+b.st);
		else if(a.en<0) turn=min(turn,-a.en);
		else turn=min(turn,b.st);
	}
	long long operator()(long long x){
		if(x<=turn) return 0;
		return 2ll*(x-turn);
	}
};
long long diff[100005];
struct node{
	int s,e,m;
	node *l, *r;
	stuff val;
	node(int S, int E){
		s=S; e=E; m=(s+e)/2;
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
			val=stuff(l->val,r->val);
		}
		else{
			val=stuff(diff[s],diff[s]);
		}
	}
	void update(int S){
		if(s==e){
			val=stuff(diff[s],diff[s]);
			return;
		}
		if(S<=m) l->update(S);
		else r->update(S);
		val=stuff(l->val,r->val);
	}
	stuff query(int S, int E){
		if(S<=s&&e<=E) return val;
		if(E<=m) return l->query(S,E);
		else if(S>m) return r->query(S,E);
		else return stuff(l->query(S,m),r->query(m+1,E));
	}
} *root;
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n;
	cin >> n;
	long long prev=-1,tot=0;
	for(int i=0; i<n; i++){
		long long x;
		cin >> x;
		if(prev!=-1){
			diff[i]=x-prev;
			tot+=abs(diff[i]);
		}
		prev=x;
	}
	root=new node(1,n-1);
	int q;
	cin >> q;
	while(q--){
		int cmd;
		cin >> cmd;
		if(cmd==1){
			int l,r;
			long long x;
			cin >> l >> r >> x;
			if(l==r){
				cout << tot-abs(diff[l-1])-abs(diff[l])+abs(diff[l-1]+x)+abs(diff[l]-x) << '\n';
			}
			else{
				stuff yay=root->query(l-1,r);
				cout << tot+yay(x) << '\n';
			}
		}
		else{
			int l,r;
			long long x;
			cin >> l >> r >> x;
			tot-=abs(diff[l-1])+abs(diff[r]);
			diff[l-1]+=x;
			diff[r]-=x;
			tot+=abs(diff[l-1])+abs(diff[r]);
			root->update(l-1);
			root->update(r);
		}
	}
}
/*5 1 1 1 1 1
5
1 2 4 1
2 2 3 1
2 4 4 2
2 3 4 1
1 3 3 2*/
