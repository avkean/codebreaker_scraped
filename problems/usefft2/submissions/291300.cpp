#include <bits/stdc++.h>
using namespace std;
#define int unsigned long long
#define fi first
#define se second
#define mp make_pair
#define pb push_back
#define LL_MAX LONG_LONG_MAX
#define LL_MIN LONG_LONG_MIN
#define stMx(a,b) a = max(a,b)
#define stMn(a,b) a = min(a,b)
typedef pair<int,int> ii;
typedef vector<int> vi;
typedef set<int> si;
typedef vector<ii> vii;
typedef set<ii> sii;
#define REP(i, a, b) for(int i = a; i < b; i++)
#define MOD 4294967296
vi primes;
bool comp[10000000];
int add(int x, int y) {return (x+y>=MOD?x+y-MOD:x+y);}
int sub(int x, int y) {return (x<y?x-y+MOD:x-y);}
void transform(vi &v) {
	// sets v[k]=sum of v[i] over all divisors i of k
	for(auto p: primes) for(int i=1;i*p<v.size();i++) v[i*p]=add(v[i*p],v[i]);
}
void transform_rev(vi &v) {
	// reverse the transform function above
	for(auto p: primes) for(int i=(v.size()-1)/p;i;i--) v[i*p]=sub(v[i*p],v[i]);
}
int32_t main(){

      	// generate all primes from 2 to 10^7
      	REP(i,2,3162) if(!comp[i]) for(int j=i*i;j<10000000;j+=i) comp[j]=1;
      	REP(i,2,10000000) if(!comp[i]) primes.pb(i);
       	int N, K; cin >> N >> K;
       	mt19937 obj(K);
       	vi A, B; A.resize(N+1); B.resize(N+1);
       	REP(i,1,N+1) A[i]=obj();
       	REP(i,1,N+1) B[i]=obj();
       	transform(A); transform(B);
       	REP(i,1,N+1) A[i]=(A[i]*B[i])%MOD;
       	transform_rev(A);
       	REP(i,1,N+1) cout<<A[i]<<" ";


   return 0;
}