#include <bits/stdc++.h>
using namespace std;
long long pref[200005],ans;
int n,hn;
struct node{
	int s,e,m;
	long long val,incv,lazy;
	node *l,*r;
	node(int S, int E){
		s=S; e=E; m=(s+e)/2;
		val=incv=0;
		lazy=-1;
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	void prop(){
		if(lazy!=-1&&s!=e){
			l->val=lazy*(m-s+1);
			r->val=lazy*(e-m);
			l->incv=lazy*(pref[m]-pref[s-1]);
			r->incv=lazy*(pref[e]-pref[m]);
			l->lazy=lazy;
			r->lazy=lazy;
			lazy=-1;
		}
	}
	void update(int S, int E, int V){
		if(S<=s&&e<=E){
			val=V*(e-s+1);
			incv=V*(pref[e]-pref[s-1]);
			lazy=V;
			return;
		}
		prop();
		if(E<=m) l->update(S,E,V);
		else if(S>m) r->update(S,E,V);
		else l->update(S,m,V), r->update(m+1,E,V);
		val=l->val+r->val;
		incv=l->incv+r->incv;
	}
	long long query(int S, int E){
		if(S<=s&&e<=E) return val;
		prop();
		if(E<=m) return l->query(S,E);
		else if(S>m) return r->query(S,E);
		else return l->query(S,m)+r->query(m+1,E);
	}
	long long incq(int S, int E){
		if(S<=s&&e<=E) return incv;
		prop();
		if(E<=m) return l->incq(S,E);
		else if(S>m) return r->incq(S,E);
		else return l->incq(S,m)+r->incq(m+1,E);
	}
} *root[2];
void rem(int s, int e, int r){
	int x=hn-e+1+(n&1),y=hn-s+1+(n&1);
	y=min(y,hn);
	if(x>y) return;
	int yey=r^1;
	if(y<hn) ans-=root[yey]->query(y+1,hn)*(y-x+1);
	ans-=root[yey]->incq(x,y)-root[yey]->query(x,y)*(x-1);
	root[r]->update(s,e,0);
}
void ins(int s, int e, int r){
	int x=hn-e+1+(n&1),y=hn-s+1+(n&1);
	y=min(y,hn);
	if(x>y) return;
	int yey=r^1;
	if(y<hn){
		ans+=root[yey]->query(y+1,hn)*(y-x+1);
	}
	ans+=root[yey]->incq(x,y)-root[yey]->query(x,y)*(x-1);
	root[r]->update(s,e,1);
}
set<pair<int,int> > cake[2];
set<pair<int,int> >::iterator it;
pair<int,int> run(int x, int y, int s){
	it=cake[s].upper_bound({x,0});
	if(it!=cake[s].begin()) it--;
	int ra=x,rb=y;
	while(it!=cake[s].end()&&it->first<=y){
		if(it->second<x){
			it++;
			continue;
		}
		ra=min(ra,it->first);
		rb=max(rb,it->second);
		//cout << it->first << ' ' << it->second << "   ";
		if(s==0) rem(it->first,it->second,0);
		else rem(n-it->second+1,n-it->first+1,1);
		it=cake[s].erase(it);
	}
	//cout << '\n';
	return {ra,rb};
}
int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    for(long long i=1; i<200005; i++) pref[i]=i+pref[i-1];
    cin >> n;
    hn=n/2;
    root[0]=new node(1,hn);
    root[1]=new node(1,hn);
    int q;
    cin >> q;
    
    for(int i=1; i<=n; i++){
		int x;
		cin >> x;
		if(!x&&i<=hn){
			cake[0].insert({i,i});
			ins(i,i,0);
		}
		else if(!x&&i>n-hn){
			cake[1].insert({i,i});
			ins(n-i+1,n-i+1,1);
		}
	}
	cout << ans << '\n';
	for(int i=0; i<q; i++){
		int a,b,t;
		cin >> a >> b >> t;
		if((n&1)&&a==hn+1) a++;
		if((n&1)&&b==hn+1) b--;
		if(a>b){
			cout << ans << '\n';
			continue;
		}
		if(b<=hn){
			pair<int,int> lol=run(a,b,0);
			if(t==0) ins(lol.first,lol.second,0),cake[0].insert({lol.first,lol.second});
			else{
				if(lol.first<a) ins(lol.first,a-1,0),cake[0].insert({lol.first,a-1});
				if(lol.second>b) ins(b+1,lol.second,0),cake[0].insert({b+1,lol.second});
			}
		}
		else if(a>n-hn){
			pair<int,int> lol=run(a,b,1);
			if(t==0) ins(n-lol.second+1,n-lol.first+1,1),cake[1].insert({lol.first,lol.second});
			else{
				if(lol.first<a) ins(n-a+2,n-lol.first+1,1),cake[1].insert({lol.first,a-1});
				if(lol.second>b) ins(n-lol.second+1,n-b,1),cake[1].insert({b+1,lol.second});
			}
		}
		else{
			int ob=b;
			b=hn;
			pair<int,int> lol=run(a,b,0);
			if(t==0) ins(lol.first,lol.second,0),cake[0].insert({lol.first,lol.second});
			else{
				if(lol.first<a) ins(lol.first,a-1,0),cake[0].insert({lol.first,a-1});
				if(lol.second>b) ins(b+1,lol.second,0),cake[0].insert({b+1,lol.second});
			}
			//cout << ans << "a ";
			a=n-hn+1, b=ob;
			lol=run(a,b,1);
			//cout << ans << "a ";
			if(t==0) ins(n-lol.second+1,n-lol.first+1,1),cake[1].insert({lol.first,lol.second});
			else{
				if(lol.first<a) ins(n-a+2,n-lol.first+1,1),cake[1].insert({lol.first,a-1});
				if(lol.second>b) ins(n-lol.second+1,n-b,1),cake[1].insert({b+1,lol.second});
			}
		}
		cout << ans << '\n';
	}
}
