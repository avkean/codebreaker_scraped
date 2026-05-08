#include <bits/stdc++.h>
using namespace std;
#define int long long 

int N;
vector<int> l, r;
int inp;
int pref[200010];
int DP[200010];
int ans;

struct line{
	int m, c;
	line(): m(0),c(-4e18){}
	line(int M, int C): m(M), c(C) {}
	int operator()(int x) {return m*x + c;}
	bool operator==(line y) {return y.m == m && y.c == c;}
};

struct lct{
	int S, E;
	int M;
	lct *l, *r;
	line ll;
	lct(int s, int e): S(s), E(e), M((S+E)/2){
		l = r = NULL;
		ll = line();
	}
	void create(){
		if(!l){
			l = new lct(S, M);
			r = new lct(M, E);
		}
	}
	void update(line y){
		bool ls = ll(S) < y(S);
		bool lm = ll(M) < y(M);
		bool le = ll(E) < y(E);
		if(lm) swap(ll, y);
		if(ls == le || S+1 == E || ll == y) return;
		create();
		if(ls != lm) l->update(y);
		else r->update(y);
	}
	int query(int x){
		if(S+1 == E) return ll(x);
		create();
		if(x < M) return max(ll(x), l->query(x));
		else return max(ll(x), r->query(x));
	}
} *root;


int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> N;
	root = new lct(0, 1e6+10);
	for(int a=0; a<N+1; a++){
		cin >> inp;
		l.push_back(inp);
	}
	for(int a=0; a<N; a++){
		cin >> inp;
		r.push_back(inp);
	}
	reverse(l.begin(), l.end());
	reverse(r.begin(), r.end());
	for(int a=0; a<N; a++){
		pref[a] = l[a+1] * r[a];
		if(a) pref[a] += pref[a-1];
	}
	//ARGHHHHHHH
	//ARGHHHHHHH
	//ARGHHHHHHH
	//ARGHHHHHHH
	//ARGHHHHHHH
	//ARGHHHHHHH
	//ARGHHHHHHH
	//ARGHHHHHHH
	//at i on r: p[i]+ max(b[i]*a[j]+DP[j]-p[j]), j <= i-1
	for(int a=-1; a<N; a++){
		//rm l[a]
		if(a==-1){
			ans = max(ans, pref[N-1]);
		}
		else{
			DP[a] = pref[a-1] + root->query(r[a]);
			//cout << a << ' ' << DP[a] << '\n';
			ans = max(ans, DP[a] + pref[N-1] - pref[a]);
		}
		//ins current line
		int m = l[a+1];
		int c = (a!=-1 ? DP[a] - pref[a] : 0);
		root->update(line(m, c));
	}
	cout << ans;
}
	