#include <bits/stdc++.h>
using namespace std;
#define int ll 
#define FOR(i,s,e) for(ll i = s; i <= (ll)e; ++i)
#define DEC(i,s,e) for(ll i = s; i >= (ll)e; --i)
#define IAMSPEED ios_base::sync_with_stdio(false); cin.tie(0);
#ifdef LOCAL
#define db(x) cerr << #x << "=" << x << "\n"
#define db2(x, y) cerr << #x << "=" << x << " , " << #y << "=" << y << "\n"
#define db3(a,b,c) cerr<<#a<<"="<<a<<","<<#b<<"="<<b<<","<<#c<<"="<<c<<"\n"
#define dbv(v) cerr << #v << ":"; for (auto ite : v) cerr << ite << ' '; cerr <<"\n"
#define dbvp(v) cerr << #v << ":"; for (auto ite : v) cerr << "{"  << ite.f << ',' << ite.s << "} "; cerr << "\n"
#define dba(a,ss,ee) cerr << #a << ":"; FOR(ite,ss,ee) cerr << a[ite] << ' '; cerr << "\n"
#else
#define db(x)
#define db2(x,y)
#define db3(a,b,c)
#define dbv(v)
#define dbvp(v)
#define dba(a,ss,ee)
#endif
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define ll long long 
#define pb push_back
#define eb emplace_back
#define all(x) (x).begin(), (x).end()
#define f first 	
#define s second
#define g0(x) get<0>(x)
#define g1(x) get<1>(x)
#define g2(x) get<2>(x)
#define g3(x) get<3>(x)
#define reach cerr << "LINE: " << __LINE__ << "\n";
typedef pair <ll, ll> pi;
typedef tuple<ll,ll,ll> ti3;
typedef tuple<ll,ll,ll,ll> ti4;
ll rand(ll a, ll b) { return a + rng() % (b-a+1); }
const int MOD = 1e9 + 7;
const int inf = (int)1e9 + 500;
const long long oo = (ll)1e18 + 500;
template <typename T> bool chmax(T& a, const T b) { return a<b ? a = b, 1 : 0; }
template <typename T> bool chmin(T& a, const T b) { return a>b ? a = b, 1 : 0; }
const int MAXN = 400005;
int n,k;
struct dat {
	int d,c,s,h;
	
};
dat A[MAXN];
map<pi,int> val;
int dp[MAXN];
int mx[MAXN];
int where[MAXN];
int st[MAXN];
int en[MAXN];
int memo[55][5005];
vector<int> stop[MAXN];
vector<int> special;
int dpdp(int x, int spent) {
	if(~memo[x][spent]){
		//db3(x,spent,memo[x][spent]);
		return memo[x][spent];
	}
	int ans = en[special[x]]; // just end here
	FOR(i,0,special.size()-1) {
		if(A[special[x]].h >= A[special[i]].s){
			if(spent+A[special[i]].c<=k)chmax(ans, A[special[i]].d + dpdp(i,spent+A[special[i]].c) + val[pi(x,i)]);			
		}
	}
	
	return memo[x][spent]=ans;
	
}
int ord[MAXN];
int32_t main() 
{
	IAMSPEED
	memset(memo,-1,sizeof memo);
	cin >> n >> k;
	FOR(i,1,n) {
		cin >> A[i].d >> A[i].c >> A[i].s >> A[i].h;
	}
	sort(A+1,A+n+1,[](dat x, dat y) {
		return x.h>y.h;
	});
	int id=0;
	FOR(i,1,n) {
		// where[i]=max j such that A[j].h >= A[i].s;
		int lo=0,hi=n+1;
		while(lo<hi-1) {
			int mid=(lo+hi)/2;
			if(A[mid].h >= A[i].s)lo=mid;
			else hi=mid;
		}
		where[i]=lo;
		if(A[i].c) {
			stop[lo].pb(id++);
		}
	}
	
	
	
	
	FOR(i,1,n) {
		if(A[i].c == 0 && A[i].h >= A[i].s) {
			cout << -1; exit(0);
		}
	}
	FOR(i,1,n){
		if(A[i].c) {
			special.pb(i);
			ord[i]=special.size()-1;
		}
	}
	vector<int> specialstack=special;
	sort(all(specialstack),[](int x, int y) {
		return A[x].s<A[y].s;
	});
	
	FOR(i,0,special.size()-1) {
		int ans=0;
		vector<int> specialstack=special;
		sort(all(specialstack),[](int x, int y) {
			return A[x].s<A[y].s;
		});
		FOR(xx,1,n) {
			if(!A[xx].c && A[special[i]].h>=A[xx].s)dp[xx]=mx[where[xx]]+A[xx].d;
			mx[xx]=max(mx[xx-1],dp[xx]);
			chmax(ans, dp[xx]);
			for(auto j:stop[xx]) {
				val[pi(i,j)]=ans;
			}
			
			/*
			while(specialstack.size()) {
				if((A[xx].h >= A[specialstack.back()].s && A[xx+1].h < A[specialstack.back()].s) || xx==n) {
					if(A[xx].h >= A[specialstack.back()].s)val[pi(i,ord[specialstack.back()])]=ans;
					
					specialstack.pop_back();
				} else {
					break;
				}
			} */
		}
		
		
		memset(dp,0,sizeof dp);
		memset(mx,0,sizeof mx);
	}
		
		
		/*
		FOR(j,0,special.size()-1) { // draw an edge from special[i] -> special[j] with some cost
			if(A[special[i]].h < A[special[j]].s)continue;
			int ans=0;
			FOR(xx,1,n){
				if(A[special[i]].h >= A[xx].s && A[xx].h >= A[special[j]].s && !A[xx].c)dp[xx]=mx[where[xx]]+A[xx].d;
				mx[xx]=max(mx[xx-1],dp[xx]);
				chmax(ans, dp[xx]);
				
				
			}
			val[pi(i,j)]=ans;
			
			memset(dp,0,sizeof dp); 
			memset(mx,0,sizeof mx);
		}
	}*/
	
	FOR(i,0,special.size()-1) {
		// what is the value i can get before going to this special node? 
		int ans = 0;
		FOR(xx,1,n) {
			
			if(!A[xx].c && A[xx].h >= A[special[i]].s)dp[xx]=mx[where[xx]]+A[xx].d;
			mx[xx]=max(mx[xx-1], dp[xx]);
			chmax(ans, dp[xx]);
		}
		st[special[i]]=ans;
		memset(dp,0,sizeof dp); 
		memset(mx,0,sizeof mx);
	}
	
	FOR(i,0,special.size()-1) {
		int ans=0;
		FOR(xx,1,n) {
			if(A[special[i]].h >= A[xx].s && !A[xx].c)dp[xx]=mx[where[xx]]+A[xx].d;
			mx[xx]=max(mx[xx-1],dp[xx]);
			chmax(ans,dp[xx]);
		}
		en[special[i]]=ans;
		memset(dp,0,sizeof dp); 
		memset(mx,0,sizeof mx);
	}


	int ans = 0;
	FOR(i,0,special.size()-1) {
		if(A[special[i]].c<=k)chmax(ans, dpdp(i,A[special[i]].c) + st[special[i]] + A[special[i]].d);
		//db2(i,ans);
	}
	FOR(xx,1,n) {
		
		if(!A[xx].c)dp[xx]=mx[where[xx]]+A[xx].d;
		mx[xx]=max(mx[xx-1],dp[xx]);
		chmax(ans,dp[xx]);
	}
	cout << ans;
}


