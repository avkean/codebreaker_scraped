#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int> ii;

int ans=0;

struct cycle{
	int sz;
	set<int> s;
	
	int norm(int i,int j){
		if (j<=i) return (j-i+sz)>>1;
		else return (j-i)>>1;
	}
	
	void calc(){
		for (set<int>::iterator it=s.begin();it!=s.end();it++){
			if (next(it)==s.end()) ans+=norm(*it,*s.begin());
			else ans+=norm(*it,*next(it));
		}
	}
	
	void ins(int i){
		set<int>::iterator l,r;
		
		r=s.lower_bound(i);
		if (r==s.end()) r=s.begin();
		if (*r==i) return;
		
		l=prev(r==s.begin()?s.end():r);
		//printf("ins: %d; %d %d\n",i,*l,*r);
		ans-=norm(*l,*r);
		
		ans+=norm(*l,i);
		ans+=norm(i,*r);
		s.insert(i);
	}
	
	void del(int i){
		set<int>::iterator l,r;
		
		r=s.find(i);
		if (r==s.end()) return;
		l=prev(r==s.begin()?s.end():r);
		r=next(r);
		if (r==s.end()) r=s.begin();
		//printf("del: %d; %d %d\n",i,*l,*r);
		ans+=norm(*l,*r);
		
		ans-=norm(*l,i);
		ans-=norm(i,*r);
		s.erase(i);
	}
	
} s[200005];

int n,q;
int nxt[200005];
int prv[200005];
ii id[200005];

int dt[200005];

ii inc(ii i){
	return ii(i.first,i.second+1);
}

void dfs(int i){
	if (dt[i]>dt[nxt[i]]) s[id[i].first].s.insert(id[i].second);
	if (id[nxt[i]]==ii(-1,-1)) {
		id[nxt[i]]=inc(id[i]);
		dfs(nxt[i]);
	}
	else{
		s[id[i].first].sz=id[i].second+1;
	}
}

int main(){
	scanf("%d",&n);
	
	for (int x=1;x<=n;x++) scanf("%d",&nxt[x]);
	for (int x=1;x<=n;x++) scanf("%d",&dt[x]);
	
	for (int x=1;x<=n;x++) {
		prv[nxt[x]]=x;
	}
	
	memset(id,-1,sizeof(id));
	for (int x=1;x<=n;x++){
		if (id[x]==ii(-1,-1)){
			id[x]=ii(x,0);
			dfs(x);
			s[x].calc();
		}
	}
	printf("%d\n",ans);
	
	scanf("%d",&q);
	
	int a,b;
	while (q--){
		scanf("%d%d",&a,&b);
		dt[a]=b;
		if (dt[a]>dt[nxt[a]]) s[id[a].first].ins(id[a].second);
		if (dt[prv[a]]>dt[a]) s[id[a].first].ins(id[prv[a]].second);
		
		if (dt[a]<dt[nxt[a]]) s[id[a].first].del(id[a].second);
		if (dt[prv[a]]<dt[a]) s[id[a].first].del(id[prv[a]].second);
		
		printf("%d\n",ans);
	}
}