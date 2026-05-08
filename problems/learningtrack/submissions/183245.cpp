#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define FOR(i,s,e) for(int i = s; i <= (int)e; ++i)
#define DEC(i,s,e) for(int i = s; i >= (int)e; --i)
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
#define reach 
#define db(x)
#define db2(x,y)
#define db3(a,b,c)
#define dbv(v)
#define dbvp(v)
#define dba(a,ss,ee)
#endif
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
#define pb push_back
#define eb emplace_back
#define all(x) (x).begin(), (x).end()
#define f first 	
#define s second
#define g0(x) get<0>(x)
#define g1(x) get<1>(x)
#define g2(x) get<2>(x)
#define g3(x) get<3>(x)
typedef pair <int, int> pi;
typedef tuple<int,int,int> ti3;
typedef tuple<int,int,int,int> ti4;
int rand(int a, int b) { return a + rng() % (b-a+1); }
const int MOD = 1e9 + 7;
const int inf = (int)1e9 + 500;
const long long oo = (long long)1e18 + 500;
template <typename T> bool chmax(T& a, const T b) { return a<b ? a = b, 1 : 0; }
template <typename T> bool chmin(T& a, const T b) { return a>b ? a = b, 1 : 0; }
const int MAXN = 1000005;
int n,m;
pi A[MAXN], B[MAXN];

struct node {
	int s,e,m,lazy;
	pi val;
	node *l=nullptr, *r=nullptr;
	node(int _s, int _e) {

		l=r=nullptr;
		s=_s;e=_e;m=(s+e)/2;

		val=pi(0,s);
		lazy=0;
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	pi value() {
		if(lazy==0)return val;
		if(s==e) {
			val.f+=lazy;
			lazy=0;
			return val;
		}
		l->lazy+=lazy;
		r->lazy+=lazy;
		val.f+=lazy;
		lazy=0;
		return val;
	}
	void update(int x, int y, int nval) {
		value();
		if(s==x&&e==y){
			lazy+=nval;
			
			return;
		}
		if(x>m)r->update(x,y,nval);
		else if(y<=m)l->update(x,y,nval);
		else l->update(x,m,nval), r->update(m+1,y,nval);
		val=max(l->value(),r->value());
	}
	pi query(int x, int y) {
		value();
		if(s==x&&e==y)return val;
		if(x>m)return r->query(x,y);
		else if(y<=m) return l->query(x,y);
		else return max(l->query(x,m), r->query(m+1,y));
	}
	void reset(){
		
		val=pi(0,e);
		lazy=0;
		if(l!=nullptr)l->reset();
		if(r!=nullptr)r->reset();
	}
} *seg=new node(0,MAXN);
int rsq[MAXN];
int range_sum(int x , int y ) { return rsq[y] - rsq[x-1]; }
int ans;
pi r1;
pi r2;
bool swapped;
int where[MAXN];
void solve() {

	
	
	memset(where, -1,sizeof where);
	memset(rsq, 0 , sizeof rsq);
	FOR(i,1,n) {
		where[A[i].f]=i;
	}
	int tot = 0;
	FOR(i,1,n) {
		tot+=A[i].s;
		rsq[i]=tot;
	}
	int s=0;
	int p=-1;
	FOR(i,1,n) {
		s+=A[i].s;
		if(s>=tot/2){
			p=i;
			break;
		}
	}
	
	stack<pi> small, big; // {index in A, index in B}
	vector<pi> SV, BV; // just maintain the same elements as the stack
	FOR(i,1,m) {
		seg->update(1,i,B[i].s);
		
		int qval=where[B[i].f];
		
		if(qval==-1) {

		} else if(qval<p) {
			while(small.size() && small.top().f < qval) {
				pi cur=small.top(); small.pop();
				SV.pop_back();
				seg->update((small.size()?small.top().s+1:1), cur.s, range_sum(1, cur.f)); // undo the minus operation
			}
			if(small.size()) {
				seg->update(small.top().s+1, i, -range_sum(1,qval));
			} else {
				seg->update(1,i,-range_sum(1,qval));
			}
			small.push({qval, i});
			SV.pb({i,qval});
		} else if(qval>p){
			while(big.size() && big.top().f > qval) {
				BV.pop_back();
				pi cur=big.top(); big.pop();
				seg->update((big.size()?big.top().s+1:1), cur.s, range_sum(cur.f,n));
			}
			if(big.size()) {
				
				seg->update(big.top().s+1,i,-range_sum(qval,n));
			} else {
				seg->update(1, i, -range_sum(qval,n));
			}
			big.push({qval,i});
			BV.pb({i,qval});
		} else {
			while(small.size() && small.top().f < qval) {
				pi cur=small.top(); small.pop();
				SV.pop_back();
				seg->update((small.size()?small.top().s+1:1), cur.s, range_sum(1, cur.f)); // undo the minus operation
			}
			while(big.size() && big.top().f > qval) {
				BV.pop_back();
				pi cur=big.top(); big.pop();
				seg->update((big.size()?big.top().s+1:1), cur.s, range_sum(cur.f,n));
			}

			small.push({qval, i});
			SV.pb({i,qval});
			big.push({qval,i});
			BV.pb({i,qval});

			seg->update(1,i,-inf*MAXN);
		}
		pi res=seg->query(1,i);
		
		if(chmax(ans, tot+res.f)) {
			r1=pi(res.s,i);
			auto it1=lower_bound(all(SV), pi(res.s, 0));
			auto it2=lower_bound(all(BV), pi(res.s, 0));
			r2=pi((it1!=SV.end())?it1->s+1:1, (it2!=BV.end())?it2->s-1:n);
			if(!swapped)swap(r1,r2);
		}
	}
	if(chmax(ans, tot)) {
		r1=pi(1,n);
		r2=pi(0,0);
		if(swapped)swap(r1,r2);
	}
	//delete seg;
}
int32_t main() 
{
	IAMSPEED
	reach
	cin >> n >> m;
	FOR(i,1,n) cin >> A[i].f;
	FOR(i,1,n) cin >> A[i].s;

	FOR(i,1,m) cin >> B[i].f;
	FOR(i,1,m) cin >> B[i].s;
	reach
	solve();
	reach
	swap(A,B);
	swap(n,m);
	swapped=1;
	reach
	seg->reset();
	reach
	solve();
	reach
	cout << ans << '\n';
	cout << r1.f <<' ' << r1.s << '\n';
	cout << r2.f << ' ' << r2.s<< '\n';
}


