#include <bits/stdc++.h>
using namespace std;

#define int long long
#define ii pair<int,int>
#define i3 pair<ii,int>
#define iii tuple<int,int,int>
#define fi first
#define se second
#define endl '\n'

#define pub push_back
#define pob pop_back
#define puf push_front
#define pof pop_front
#define lb lower_bound
#define ub upper_bound

#define rep(x,start,end) for(int x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

const int N=1000005;

#define dd long double

dd sq(dd x){
	return x*x;
}

int n,m;
vector<iii> edges;
int L[N];
int R[N];

struct UFDS{
	int p[N];
	
	int nonce;
	int id[N];
	
	void reset(){
		nonce++;
	}
	
	int par(int x){
		if (p[x]==x) return x;
		else return p[x]=par(p[x]);
	}
	
	void init(int a){
		if (id[a]!=nonce) p[a]=a,id[a]=nonce;
	}
	
	void init(i3 E){
		init(E.fi.fi);
		init(E.fi.se);
	}
	
	bool unions(int a,int b){
		a=par(a),b=par(b);
		if (a==b) return false;
		p[a]=b;
		return true;
	}

	bool unions(i3 E){
		init(E);
		return unions(E.fi.fi,E.fi.se);
	}
	
	i3 compress(i3 E){
		init(E);
		E.fi.fi=par(E.fi.fi);
		E.fi.se=par(E.fi.se);
		return E;
	}
} ufds,compress;

void change(int i,int j){
	//cout<<i<<" "<<j<<endl;
	R[i]=L[j]=get<2>(edges[i])+get<2>(edges[j]);
}

void solve(vector<i3> rem, vector<i3> add){
	//cout<<"debug: "<<endl;
	//for (auto [a,b]:rem) cout<<b<<" "; cout<<endl;
	//for (auto [a,b]:add) cout<<b<<" "; cout<<endl;
	
	if (sz(add)==1){
		if (!rem.empty()) change(rem[0].se,add[0].se);
	}
	else{
		rep(i,0,2){
			vector<i3> reml,remr;
			
			vector<i3> tadd;
			if (i==1) tadd=vector<i3>(add.begin(),add.begin()+sz(add)/2);
			else tadd=vector<i3>(add.begin()+sz(add)/2,add.end());
			
			ufds.reset();
			compress.reset();
			
			for (auto it:tadd){
				if (ufds.unions(it)){
					remr.pub(it);
				}
			}
			
			for (auto it:rem){
				if (ufds.unions(it)){
					compress.unions(it);
					remr.pub(it);
				}
				else{
					reml.pub(it);
				}
			}
			
			for (auto &it:reml) it=compress.compress(it);
			for (auto &it:tadd) it=compress.compress(it);
			
			solve(reml,tadd);
			
			rem=remr;
		}
	}
}

dd getVar(vector<int> v){
	dd mean=0;
	for (auto it:v) mean+=it;
	mean/=sz(v);
	
	dd var=0;
	for (auto it:v) var+=(it-mean)*(it-mean);
	
	return var/sz(v);
}

double solve(signed N,signed M,vector<signed> U,vector<signed> V,vector<signed> W){
	n=N,m=M;
	rep(x,0,m){
		edges.pub({U[x],V[x],W[x]});
	}
	
	sort(all(edges),[](iii i,iii j){
		return get<2>(i)<get<2>(j);
	});
	
	rep(x,0,m) L[x]=-1,R[x]=-1;
	
	vector<i3> add;
	rep(x,m,0) add.pub({{get<0>(edges[x]),get<1>(edges[x])},x});
	solve({},add);
	
	dd sqsum=0;
	dd sum=0;
	
	rep(x,0,m) if (L[x]==-1){
		double w=get<2>(edges[x]);
		sqsum+=sq(w)/(n-1);
		sum+=w/(n-1);
	}
	
	//rep(x,0,m) cout<<L[x]<<" "<<R[x]<<endl;
	
	dd ans= sqsum - sq(sum);
	
	vector<int> l,r;
	rep(x,0,m) if (L[x]!=-1) l.pub(x);
	rep(x,0,m) if (R[x]!=-1) r.pub(x);
	
	sort(all(l),[](int i,int j){
			return L[i]<L[j];
	});
	sort(all(r),[](int i,int j){
			return R[i]<R[j];
	});
	
	rep(x,0,sz(l)){
		dd w=get<2>(edges[l[x]]);
		sqsum+=sq(w)/(n-1);
		sum+=w/(n-1);
		
		w=get<2>(edges[r[x]]);
		sqsum-=sq(w)/(n-1);
		sum-=w/(n-1);
		
		if (x==sz(l)-1 || L[l[x]]!=L[l[x+1]]){	
			ans=min(ans, sqsum - sq(sum));
		}
	}
	
	return ans;
}