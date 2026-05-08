#include <bits/stdc++.h>
using namespace std;

char str[300005];
int n;
long long arr[300005];
int lcp[300005];
int sufarr[300005];
int invsuf[300005];

int temp[300005];
int invpos[300005];

const long long INF = 1000000001LL;

struct m2{
	long long mn2,mn,mx2,mx;
	m2(){
	}
	m2(int v){
		mn = v;
		mx = v;
		mn2 = INF;
		mx2 = -INF;
	}
};

m2 mer(m2 a, m2 b){
	m2 ans = m2();
	if (a.mn<b.mn){
		ans.mn2 = min(a.mn2,b.mn);
		ans.mn = a.mn;
	}
	else{
		ans.mn2 = min(a.mn,b.mn2);
		ans.mn = b.mn;
	}
	if (a.mx>b.mx){
		ans.mx2 = max(a.mx2,b.mx);
		ans.mx = a.mx;
	}
	else{
		ans.mx2 = max(a.mx,b.mx2);
		ans.mx = b.mx;
	}
	return ans;
}

struct node{
	int s,e;
	m2 v;
	node *l,*r;
	node (int _s, int _e){
		s = _s; e = _e;
		v = m2();
		//printf("nw %lld %lld\n",s,e);
		if (s!=e){
			l = new node(s,(s+e)/2);
			r = new node((s+e)/2+1,e);
		}
	}
	void upd(int pos, long long val){
		//printf("upd %lld %lld, %lld %lld\n",s,e,pos,val);
		if (s==e){
			v = m2(val);
			return;
		}
		if (pos<=(s+e)/2){
			l->upd(pos,val);
		}
		else{
			r->upd(pos,val);
		}
		v = mer(l->v,r->v);
		//assert(v.mx*v.mx2!=64);
	}
	m2 qu(int a, int b){
		if (a<=s && e<=b) return v;
		if (b<=(s+e)/2) return l->qu(a,b);
		if (a>(s+e)/2) return r->qu(a,b);
		return mer(l->qu(a,b),r->qu(a,b));
	}
}*root;

struct node2{
	int s,e;
	long long v1[600005],v2[600005];
	node2(int _s, int _e){
		s = _s; e = _e;
		for (int x = 0; x<600005; x++){
			v1[x] = 0;
			v2[x] = -INF*INF;
		}
	}
	void add(int a, int b, long long val){
		a++;b+=2;
		for (a += e-s+1,b+=e-s+1 ; a!=b; a>>=1,b>>=1){
			//printf("%d %d\n",a,b);
			if (a&1) {
				v1[a] += val;
				a++;
			}
			if (b&1){
				b--;
				v1[b] += val;
			}
		}
	}
	void mxto_(int a, int b, long long val, long long val2){
		a++; b+=2;
		
		for (a += e-s+1,b+=e-s+1 ; a!=b; a>>=1,b>>=1){
			//printf("%d %d\n",a,b);
			if (a&1) {
				v1[a] += val2;
				v2[a] = max(v2[a],val);
				a++;
			}
			if (b&1){
				b--;
				v1[b] += val2;
				v2[b] = max(v2[b],val);
			}
		}
	}
	void trav(vector<pair<long long, long long> > &a, long long tv1, long long tv2){
		a.resize(e-s+1);
		for (int x = s; x<=e; x++){
			long long t1 = tv1;
			long long t2 = tv2;
			for (int t = x+e-s+2; t>0; t>>=1){
				//printf("t %d v1 %lld v2 %lld\n",t,v1[t],v2[t]);
				t1 += v1[t];
				t2 = max(t2,v2[t]);
			}
			a[x] = {t1,t2};
		}
	}
}*root2;

struct node3{
	int s,e;
	pair<int,int> v[600005];
	node3(int _s, int _e){
		s = _s; e = _e;
		int myn = e-s+1;
		for (int x = 0; x<e+myn; x++) v[x] = {INF,INF};
		for (int x = s; x<=e; x++){
			v[x+myn]={lcp[x],x};
			for (int t = (x+myn)>>1; t>0; t>>=1){
				v[t] = min(v[t],{lcp[x],x});
			}
		}
	}
	pair<int,int> qu(int a, int b){
		b++;
		pair<int,int> ans = {INF,INF};
		for (a += e-s+1,b+=e-s+1 ; a!=b; a>>=1,b>>=1){
			if (a&1) {
				ans = min(ans,v[a]);
				a++;
			}
			if (b&1){
				b--;
				ans = min(ans,v[b]);
			}
		}
		return ans;
	}
}*root3;

void rec(int a, int b, int bef){
	if (a>=b) return;
	//printf("rec %lld %lld %lld\n",a,b,bef);
	auto res = root3->qu(a+1,b);
	//printf("ret %lld %lld\n",res.first,res.second);
	int rpos = res.second;
	int rval = res.first;
	vector<int> br;
	br.push_back(rpos);
	//printf("rval %lld\n",rval);
	//printf("br add %lld\n",rpos);
	while (rpos<b){
		res = root3->qu(rpos+1,b);
		if (res.first!=rval) break;
		br.push_back(res.second);
		rpos = res.second;
		//printf("br add %lld\n",res.second);
	}
	long long num1 = b-a+1;
	m2 res2 = root->qu(a,b);
	//assert(res2.mx*res2.mx2!=64);
	if (res2.mn2!=INF)
		root2->mxto_(bef+1,rval,max(res2.mn*res2.mn2,res2.mx*res2.mx2),(num1*(num1-1))/2);
	else{
		root2->add(bef+1,rval,(num1*(num1-1))/2);
	}
	int st = a;
	for (auto x : br){
		rec(st,x-1,rval);
		st = x;
	}
	rec(st,b,rval);
}

vector<pair<pair<int,int>,int> > rds[300005];

void sort2(vector<pair<pair<int,int>,int> > &a){
	for (int x = 0; x<n+5; x++){
		rds[x].clear();
	}
	for (auto &x : a){
		rds[x.first.second+1].push_back(x);
		//printf("push %lld %lld\n",x.first.second,x.second);
	}
	int c = 0;
	for (int x = 0; x<n+5; x++){
		for (auto &y : rds[x]){
			a[c] = y;
			c++;
		}
		if (c==a.size()) break;
	}	
	
	/*for (int x = 0; x+1<a.size(); x++){
		printf("%lld %lld, %lld %lld\n",a[x].first.first,a[x].first.second,a[x+1].first.first,a[x+1].first.second);
		assert(a[x].first.second<=a[x+1].first.second);
	}*/
	for (int x = 0; x<max(n+5,200); x++){
		rds[x].clear();
	}
	for (auto &x : a){
		rds[x.first.first].push_back(x);
	}
	 c = 0;
	for (int x = 0; x<max(n+5,200); x++){
		for (auto &y : rds[x]){
			a[c] = y;
			c++;
		}
		if (c==a.size()) break;
	}	
	/*for (int x = 0; x+1<a.size(); x++){
		printf("%lld %lld, %lld %lld\n",a[x].first.first,a[x].first.second,a[x+1].first.first,a[x+1].first.second);
		assert(a[x].first<=a[x+1].first);
	}*/
}

void scanll(long long &a){
	a = 0;
	char ch = ' ';
	bool neg = false;
	while ((ch&48)!=48) {
		ch = getchar_unlocked();
		neg = neg || ch=='-';
	}
	while ((ch&48)==48) {
		a = (a<<3)+(a<<1)+(ch^48);
		ch = getchar_unlocked();
	}
	if (neg) a = -a;
}

main(){
	scanf("%d",&n);
	scanf("%s",str);
	for (int x = 0; x<n; x++){
		scanll(arr[x]);
	}
	str[n] = '$';
	vector<pair<pair<int,int>,int> > stuff;
	vector<pair<pair<int,int>,int> > stuff2;
	for (int x = 0; x<=n; x++){
		stuff.push_back({{(int)str[x],0},x});
	}
	sort(stuff.begin(),stuff.end());
	for (int t = 1; t<=n+1; t<<=1){
		stuff2.clear();
		int c1 = 0;
		for (int x = 0; x<=n; x++){
			if (x!=0 && stuff[x].first!=stuff[x-1].first) c1++;
			temp[x] = c1;
			invpos[stuff[x].second] = x;
		}
		for (int x = 0; x<=n; x++){
			int t2 = stuff[x].second+t<=n?temp[invpos[stuff[x].second+t]]:-1;
			stuff2.push_back({{temp[x],t2},stuff[x].second});
			//printf("push %lld %lld %lld\n",temp[x],t2,stuff[x].second);
		}
		sort2(stuff2);
		swap(stuff,stuff2);
	/*for (int x = 0; x<=n; x++){
		printf("%lld ",lcp[x]);
		printf("%s\n",str+stuff[x].second);
	}*/
	}
	for (int x = 0; x<=n; x++){
		sufarr[x] = stuff[x].second;
		invsuf[sufarr[x]] = x;
	}
	int cur = 0;
	for (int x = 0; x<n; x++){
		cur--;
		cur = max(cur,0);
		while (x+cur<=n && cur+sufarr[invsuf[x]-1]<=n && str[x+cur]==str[sufarr[invsuf[x]-1]+cur]){
			cur++;
		}
		lcp[invsuf[x]] = cur;
	}
	
	root = new node(1,n);
	for (int x = 1; x<=n; x++){
		root->upd(x,arr[sufarr[x]]);
	}
	root2 = new node2(0,n-1);
	root3 = new node3(1,n);
	rec(1,n,-1);
	vector<pair<long long,long long> > ans2;
	root2->trav(ans2,0LL,-INF*INF);
	for (auto &x : ans2){
		printf("%lld %lld\n",x.first,x.second==-INF*INF?0LL:x.second);
	}
	
	//printf("root2 v %lld %lld\n",root2->v1,root2->v2);
}
