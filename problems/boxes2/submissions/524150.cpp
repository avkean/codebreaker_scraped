#include <iostream>
using namespace std;
using ll=long long;

#ifdef IOI
#include <cassert>
const constexpr int _bsz=1<<22;
const constexpr ll mod=1e9+7;
struct mint { ll v; mint() { v=0; }
    mint(ll V) { v=(V%mod+mod)%mod; }};
mint operator+(mint x, mint y) { return mint(((x.v+y.v)%mod+mod)%mod); }
mint operator-(mint x, mint y) { return x+mint(-y.v); }
mint operator*(mint x, mint y) { return mint(((x.v*y.v)%mod+mod)%mod); }
mint &operator+=(mint &x, mint y) { x=x+y; return x; }
mint &operator-=(mint &x, mint y) { x=x-y; return x; }
mint &operator*=(mint &x, mint y) { x=x*y; return x; }
mint pow(mint x, ll y) { mint z=1; y%=mod-1;
    while (y>0) { if (y&1) z*=x; x*=x; y/=2; } return z; }
mint operator/(mint x, mint y) { return x*pow(y, mod-2); }
mint &operator/=(mint &x, mint y) { x=x/y; return x; }
inline namespace fi { char _bf[_bsz]; int _p, _l;
char rchar() { if (_p==_l) {
		_p=0; _l=int(fread(_bf, 1, _bsz, stdin));
		if (!_l) return EOF; } return _bf[_p++]; }
ll rint() { ll x, s=1; char c;
	while (!isdigit(c=rchar())) if (c=='-') s*=-1; x=ll(c-'0');
	while (isdigit(c=rchar())) { x=x*10+ll(c-'0'); } return x*s; }}
inline namespace fo { char _bf[bsz]; int _p;
void flout() { fwrite(_bf, 1, _p, stdout); _p=0; }
void pchar(char c) { if (_p==bsz) flout(); _bf[_p++]=c; }
void pint(ll x, char end) { static char nbf[100];
	if (x<0) { pchar('-'); x*=-1; } int l=0;
	for (; x>=10; x/=10) nbf[l++]=char('0'+(x%10));
	pchar(char('0'+x)); while (l>0) pchar(nbf[--l]); pchar(end); }
void init() { assert(atexit(flout)==0); }}
#endif

const int MN=2e5+13;
int n;
ll l[MN], r[MN], pre[MN]={0};
ll dp[MN];

struct line
{
    ll a=0, b=-1e18;
    ll operator()(ll x) { return a*x+b; }
    bool operator==(line x) { return a==x.a && b==x.b; }
};
struct LCT
{
    int l, r, mid;
    line v;
    LCT *lptr, *rptr;
    
    LCT(int L, int R)
    {
        l=L; r=R; mid=(l+r)>>1;
        lptr=rptr=NULL;
    }
    void build()
    {
        if (lptr==NULL) lptr=new LCT(l, mid);
        if (rptr==NULL) rptr=new LCT(mid+1, r);
    }
    void ins(line x)
    {
        bool bl=(x(l)>v(l)), bm=(x(mid)>v(mid)), br=(x(r)>v(r));
        if (bm) swap(x, v);
        if (l==r || x==v || bl==br) return;
        build();
        if (bl!=bm) lptr->ins(x);
        else rptr->ins(x);
    }
    ll qry(ll x)
    {
        if (l==r || lptr==NULL) return v(x);
        build();
        if (x<=mid) return max(v(x), lptr->qry(x));
        else return max(v(x), rptr->qry(x));
    }
} *lct;

void driver()
{
    lct=new LCT(1, 1e6);
	cin>>n;
    for (int i=1; i<=n+1; i++) cin>>l[i];
    for (int i=1; i<=n; i++)
    {
        cin>>r[i];
        pre[i]=pre[i-1]+l[i]*r[i];
    }
    dp[n+1]=0; lct->ins({l[n+1], dp[n+1]+pre[n]});
    for (int i=n; i>=1; i--)
    {
        dp[i]=lct->qry(r[i])-pre[i];
        lct->ins({l[i], dp[i]+pre[i-1]});
    }
    ll z=0, s=0;
    for (int j=1; j<=n; j++)
    {
        s+=l[j]*r[j];
        z=max(z, dp[j+1]+s);
    }
    cout<<max(dp[1], z)<<endl;
}
int main()
{
	int t=1; //cin>>t;
	while (t--) driver();
	return 0;
}