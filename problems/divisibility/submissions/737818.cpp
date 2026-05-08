#include <bits/stdc++.h>

#define forn(i,n) for(int i=0;i<int(n);++i)
#define fort(i,n) for(int i=0;i<=int(n);++i)
#define fori(i,a,n) for(int i=a;i<int(n);++i)
#define forit(i,a,n) for(int i=a;i<=int(n);++i)
#define ALL(v) v.begin(),v.end()
#define SZ(v) (int)v.size()

#define DBG(a) cerr<<#a<<" = "<<(a)<<endl
#define DBGA(a) cerr<<#a<<" = "<<(a)<<", ";
#define DBG2(a,b) do{DBGA(a)DBG(b);}while(0)
#define DBG3(a,b,c) do{DBGA(a)DBGA(b)DBG(c);}while(0)
#define DBG4(a,b,c,d) do{DBGA(a)DBGA(b)DBGA(c)DBG(d);}while(0)

#define LINE cerr<<"===================================="<<endl

using namespace std;

template<typename T>
ostream &operator<<(ostream &os, const vector<T> &v){
	os<<"[";
	forn(i,v.size()){
		if(i) os<<" ";
		os<<v[i];
	}
	os<<"]";
	return os;
}

typedef long long ll;
typedef long double ld;

const int MAXN = 10005, MAXK = 105;

int n, k;
vector<int> a;
int dp[MAXN][MAXK];

inline int mod(int x){
	return (x%k+k)%k;
}

bool run(int i, int j){
	if(dp[i][j] != -1) return dp[i][j];
	if(i==n) return (dp[i][j] = (j==0));
	bool ret = run(i+1,mod(j+a[i]));
	if(i) ret |= run(i+1,mod(j-a[i]));
	return (dp[i][j] = ret);
}

void solve(){
	
	cin>>n>>k;
	a.resize(n);
	for(int &x: a) cin>>x;
	forn(i,MAXN) forn(j,MAXK) dp[i][j] = -1;
	if(run(0,0)) cout<<"Divisible\n";
	else cout<<"Not divisible\n";
	
}

int main() {
	
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	#ifdef LOCAL
		assert(freopen("input.in", "r", stdin));
		//~ freopen("output.out", "w", stdout);
	#endif
	
	#ifdef LOCAL
	int tcs; cin>>tcs;
	while(tcs--)
	#endif
	solve();

	return 0;
}
