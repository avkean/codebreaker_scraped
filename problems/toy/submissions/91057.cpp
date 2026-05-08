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
#define reach cerr << "LINE: " << __LINE__ << "\n";
#else
#define db(x)
#define db2(x,y)
#define db3(a,b,c)
#define dbv(v)
#define dbvp(v)
#define dba(a,ss,ee)
#define reach 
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
typedef pair <ll, ll> pi;
typedef tuple<ll,ll,ll> ti3;
typedef tuple<ll,ll,ll,ll> ti4;
ll rand(ll a, ll b) { return a + rng() % (b-a+1); }
const int MOD = 1e9 + 7;
const int inf = (int)1e9 + 500;
const long long oo = (ll)1e18 + 500;
template <typename T> void chmax(T& a, const T b) { a=max(a,b); }
template <typename T> void chmin(T& a, const T b) { a=min(a,b); }
const int MAXN = 100005;

int n;
int A[MAXN], U[MAXN], B[MAXN], W[MAXN], P[MAXN];
int sum[MAXN];
int v;
/*
void dfs(int x) {
	sum[x]=U[x]+W[x];
	if(A[x]){
		dfs(A[x]);
		sum[x]+=sum[A[x]];
	}
	if(B[x]){
		dfs(B[x]);
		sum[x]+=sum[B[x]];
	}
}*/
int ans;
void fail(){
	cout<<-1;exit(0);
}
void up(int x) {
	db(x);
	if(x==1)return;
	int p=P[x];
	if(A[p] == x) {//left child
		if(U[p]<ans)fail();
		if(U[p] < W[p]) {
			int need = ans;
			ans += W[p] - U[p];
			ans += need - 1;
			up(p);
		} else {
			int need=ans;
			if(U[p] - W[p] + 1 >= need) { //dont need the right one at all
				up(p);
			} else {
				need -= (U[p] - W[p] + 1);
				ans += need;
				up(p);
			}
		}
	} else {
		if(W[p]<ans)fail();
		if(W[p] < U[p]) {
			int need=ans;
			ans += U[p] - W[p] + 1;
			ans += need - 1;
			up(p);
		} else {
			int need=ans;
			if(W[p] - U[p] >= need) {
				up(p);
			} else {
				need -= (W[p] - U[p]);
				ans += need;
				up(p);
			}
		}
	}
}

int32_t main() 
{
	IAMSPEED
	cin >> n;
	FOR(i,1,n) {
		cin >> A[i] >> U[i] >> B[i] >> W[i];
		P[A[i]]=i;
		P[B[i]]=i;
	}
	ans=1;
	cin >> v;
	up(v);
	cout<<ans;
}