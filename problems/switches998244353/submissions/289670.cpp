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
int rev[2097152];
int add(int a, int b) {return (a+b>=MOD?a+b-MOD:a+b);}
int sub(int a, int b) {return (a<b?a-b+MOD:a-b);}
int mul(int a, int b) {return (a*b)%MOD;}
int exp(int a, int b) {
    int ans=1, basepow=a;
    REP(i,0,30) {
        if((1<<i)&b) ans=mul(ans,basepow);
        basepow=mul(basepow,basepow);
    }
    return ans;
}
void fft(vi &v, int sz, bool inv) {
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
vi multiply(vi a, vi b) {
    vi fa(a.begin(), a.end()), fb(b.begin(), b.end());
    int n = 1;
    while (n < a.size() + b.size())  n <<= 1;
    fa.resize(n);
    fb.resize(n);
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        rev[i] = j;
    }
    fft(fa, n, false);
    fft(fb, n, false);
    for (int i = 0; i < n; i++) fa[i]=mul(fa[i],fb[i]);
    fft(fa, n, true);

    return fa;
}
int32_t main() {
	int N, T, odd=0, cnt=0, fact=1; cin >> N >> T;
    string S; cin >> S;
    REP(i,0,N) if(S[i]&1) odd++;
    vi sinh_poly, cosh_poly; int choose=1, mulfact=exp(499122177,N);
    REP(k,0,odd+1) {
        sinh_poly.pb(mul(choose,((odd-k)&1)?998244352:1));
        choose=mul(choose,mul(odd-k,exp(k+1,MOD-2)));
    }
    choose=1;
    REP(k,0,N-odd+1) {
        cosh_poly.pb(mul(choose,mulfact));
        choose=mul(choose,mul(N-odd-k,exp(k+1,MOD-2)));
    }
    vi ans=multiply(sinh_poly,cosh_poly);
    REP(i,0,ans.size()) cnt=add(cnt,mul(ans[i],exp((2*i-N+MOD)%MOD,(T-1)%(MOD-1)+1)));
    cout<<cnt;
}