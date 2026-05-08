#include <iostream>
#include <algorithm>
#include <set>
#include <tuple>
using namespace std;
using ll=long long;
using ti3=tuple<ll, ll, int>;

//#ifdef IOI
#include <cassert>
#include <chrono>
clock_t _st=clock(); const int _bsz=1<<22; const ll _mod=1e9+7;
struct mint { ll v; mint() { v=0; } mint(ll V) { v=(V%_mod+_mod)%_mod; }};
mint operator+(mint x, mint y) { return mint(((x.v+y.v)%_mod+_mod)%_mod); }
mint operator-(mint x, mint y) { return x+mint(-y.v); }
mint operator*(mint x, mint y) { return mint(((x.v*y.v)%_mod+_mod)%_mod); }
mint &operator+=(mint &x, mint y) { x=x+y; return x; }
mint &operator-=(mint &x, mint y) { x=x-y; return x; }
mint &operator*=(mint &x, mint y) { x=x*y; return x; }
mint pow(mint x, ll y) { mint z=1; y%=_mod-1;
    while (y) { if (y&1) z*=x; x*=x; y/=2; } return z; }
mint operator/(mint x, mint y) { return x*pow(y, _mod-2); }
mint &operator/=(mint &x, mint y) { x=x/y; return x; }
inline namespace fi { char _bf[_bsz]; int _p, _l;
char rchar() { if (_p==_l) {
		_p=0; _l=int(fread(_bf, 1, _bsz, stdin));
		if (!_l) return EOF; } return _bf[_p++]; }
ll rint() { ll x, s=1; char c;
	while (!isdigit(c=rchar())) if (c=='-') s*=-1; x=ll(c-'0');
	while (isdigit(c=rchar())) x=x*10+ll(c-'0'); return x*s; }}
inline namespace fo { char _bf[_bsz]; int _p;
void flout() { fwrite(_bf, 1, _p, stdout); _p=0; }
void pchar(char c) { if (_p==_bsz) flout(); _bf[_p++]=c; }
void pint(ll x, char c='\n') { static char _nbf[100];
	if (x<0) { pchar('-'); x*=-1; } int l=0;
	for (; x>=10; x/=10) _nbf[l++]=char('0'+(x%10));
	pchar(char('0'+x)); while (l) pchar(_nbf[--l]); pchar(c); }
void _init() { assert(atexit(flout)==0); }}
double _ttk=double(clock()-_st)/CLOCKS_PER_SEC;
//#endif

const int MN=2e5+13, MK=113;
int n, m, k;
ll a[MN], b[MN], c[MN];
int ans[MN];
ti3 rk[MN];
set<int> s;

void init()
{
	for (ll x=1; x<=n; x++)
	{
        auto &[l, r, id]=rk[x];
		l=1; r=m; id=x;
		for (int i=1; i<=k; i++)
		{
			ll t;
			if (b[i]<0)
			{
				t=(c[i]-x*a[i])/b[i];
				while (x*a[i]+t*b[i]>c[i]) t++;
				while (x*a[i]+(t-1)*b[i]<=c[i]) t--;
				l=max(l, t);
			}
			else if (b[i]==0)
			{
				if (x*a[i]>c[i])
				{
					l=m;
					r=1;
				}
			}
			else
			{
				t=(c[i]-x*a[i])/b[i];
				while (x*a[i]+t*b[i]>c[i]) t--;
				while (x*a[i]+(t+1)*b[i]<=c[i]) t++;
				r=min(r, t);
			}
		}
		if (l>r || l<=0 || l>m || r<=0 || r>m) l=r=-1;
	}
}

void driver()
{
    n=rint(); m=rint(); k=rint();
    for (int i=1; i<=k; i++)
    {
        a[i]=rint();
        b[i]=rint();
        c[i]=rint();
    }
    init();
    sort(rk+1, rk+n+1, [](ti3 x, ti3 y) { return get<1>(x)<get<1>(y); });
    for (int i=1; i<=m; i++) s.insert(i);
    for (int i=1; i<=n; i++)
    {
        auto [l, r, id]=rk[i];
        if (l==-1)
        {
            ans[id]=-1;
            continue;
        }
        auto it=s.lower_bound(l);
        if (it!=s.end() && *it<=r)
        {
            ans[id]=*it;
            s.erase(it);
        }
        else ans[id]=-1;
    }
    int cnt=0;
    for (int i=1; i<=n; i++) if (ans[i]!=-1) cnt++;
    pint(cnt);
    for (int i=1; i<=n; i++) if (ans[i]!=-1) { pint(i, ' '); pint(ans[i]); }
}
int main()
{
    _init();
	int t=1; //cin>>t;
	while (t--) driver();
	return 0;
}