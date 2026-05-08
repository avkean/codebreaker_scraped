// i should probably mug for smo open instead
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
#define mp make_pair
#define pb push_back
#define LL_MAX LONG_LONG_MAX
#define LL_MIN LONG_LONG_MIN
#define speed ios_base::sync_with_stdio(false); cin.tie(0)
#define stMx(a,b) a = max(a,b)
#define stMn(a,b) a = min(a,b)
typedef pair<int,int> ii;
typedef vector<int> vi;
typedef set<int> si;
typedef vector<ii> vii;
typedef set<ii> sii;
#define REP(i, a, b) for(int i = a; i < b; i++)
#define MOD 998244353
#define POWTWO (1<<23)
#define PRIROOT 3
#define PRIROOT_INV 332748118
// fft code source: cp-algorithms
int rev[4194304];
int add(int a, int b) {return (a+b>=MOD?a+b-MOD:a+b);}
int sub(int a, int b) {return (a<b?a-b+MOD:a-b);}
int mul(int a, int b) {return (a*b)%MOD;}
int exp(int a, int b) {
    if(!b) return 1;
    return (exp(a*a%MOD,b>>1)*(b&1?a:1))%MOD;
}
void fft(vector<int> &v, int sz, bool inv) {
    REP(i,1,sz) if(i<rev[i]) swap(v[i], v[rev[i]]);
    for(int len = 2; len <= sz; len <<= 1) {
        int root_len=exp(inv?PRIROOT_INV:PRIROOT,MOD/len);
        for(int i = 0; i < sz; i += len) {
            int w = 1;
            REP(j, 0, len/2) {
                int even = v[i+j], odd = mul(v[i+j+len/2],w);
                v[i+j]=add(even,odd);
                v[i+j+len/2]=sub(even,odd);
                w=mul(w,root_len);
            }
        }
    }
    if(inv) for(int &x: v) x=mul(x,exp(sz,MOD-2));
}
vector<long long> multiply(vector<int> &a) {
    vector<int> fa(a.begin(), a.end());
    int n = 1;
    while (n < a.size() * 2)  n <<= 1;
    fa.resize(n);
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        rev[i] = j;
    }
    fft(fa, n, false);
    for (int i = 0; i < n; i++) fa[i]=mul(fa[i],fa[i]);
    fft(fa, n, true);

    vector<long long> result(n);
    for (int i = 0; i < n; i++)
        result[i] = fa[i];
    return result;
}
inline void read19(int& x) {
    x = 0;
    char ch = getchar_unlocked();
    while (ch < '0' || ch > '9') ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9' ) {
        x = (x << 4) + (x << 1) + x + (ch & 15);
        ch = getchar_unlocked();
    }
}
inline void read10(int& x) {
    x = 0;
    char ch = getchar_unlocked();
    while (ch < '0' || ch > '9') ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9' ) {
        x = (x << 3) + (x << 1) + (ch & 15);
        ch = getchar_unlocked();
    }
}
int32_t main() {
	int N, Q, A; read10(N); read10(Q);
	vi v; v.resize(1303210,0);
	REP(i,0,N) {read19(A); v[A]++;}
	vi u(1303210,0); for(int i=0;i<1303210;i++) if(v[i]>998) {u[i]=v[i];v[i]=0;}
	vector<int> U, V, v1;
	for(int i=0;i<1303210;i++) if(u[i]) U.push_back(i);
	for(int i=0;i<1303210;i++) if(v[i]) V.push_back(i);
	v1=multiply(v);
	for(auto i: U) for(auto j: V) v1[i+j]+=2*u[i]*v[j];
	for(auto i: U) for(auto j: U) v1[i+j]+=u[i]*u[j];
	REP(i,0,Q) {read19(A);cout<<v1[A]<<"\n";}
}