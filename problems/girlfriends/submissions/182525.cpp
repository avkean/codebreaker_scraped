
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define endl '\n'
#define rep(x,start,end) for(auto x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define sz(x) (int)(x).size()

long long n,k;
const int MOD=998244353;

inline long long qexp(long long b, long long p){
    long long res=1;
    while (p){
        if (p&1) res=(res*b)%MOD;
        b=(b*b)%MOD;
        p>>=1;
    }
    return res;
}

inline long long inv(int i){
    return qexp(i,MOD-2);
}

inline long long norm (long long i){
	if (i<0) i+=MOD;
	return i;
}

const ll mod = (119 << 23) + 1, root = 62;
typedef vector<ll> vl;
void ntt(vl &a) {
	int n = sz(a), L = 31 - __builtin_clz(n);
	static vl rt(2, 1);
	for (static int k = 2, s = 2; k < n; k *= 2, s++) {
		rt.resize(n);
		ll z[] = {1, qexp(root, mod >> s)};
		rep(i,k,2*k) rt[i] = rt[i / 2] * z[i & 1] % mod;
	}
	vector<int> rev(n);
	rep(i,0,n) rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
	rep(i,0,n) if (i < rev[i]) swap(a[i], a[rev[i]]);
	for (int k = 1; k < n; k *= 2)
		for (int i = 0; i < n; i += 2 * k) rep(j,0,k) {
			ll z = rt[j + k] * a[i + j + k] % mod, &ai = a[i + j];
			a[i + j + k] = ai - z + (z > ai ? mod : 0);
			ai += (ai + z >= mod ? z - mod : z);
		}
}
vl conv(const vl &a, const vl &b) {
	if (a.empty() || b.empty()) return {};
	int s = sz(a) + sz(b) - 1, B = 32 - __builtin_clz(s), n = 1 << B;
	int inv = qexp(n, mod - 2);
	vl L(a), R(b), out(n);
	L.resize(n), R.resize(n);
	ntt(L), ntt(R);
	rep(i,0,n) out[-i & (n - 1)] = (ll)L[i] * R[i] % mod * inv % mod;
	ntt(out);
	return {out.begin(), out.begin() + s};
}

vector<long long> inv(vector<long long> i){
	vector<long long> res,tmp;
	res.push_back(inv(i[0]));

	for (int x=1;x<=12;x++){
		tmp=conv(i,res);
		for (auto &it:tmp) it=(it==0?0:MOD-it);
		tmp[0]=(tmp[0]+2)%MOD;
		res=conv(res,tmp);
		while (res.size()>(1<<x)) res.pop_back();
	}

	return res;
}

vector<long long> rev(vector<long long> i){
	reverse(i.begin(),i.end());
	return i;
}

vector<long long> inv_mod;

vector<long long> mul(vector<long long> &s, vector<long long> &t,vector<long long> &mod, int m){
    vector<long long> res=conv(s,t);

    vector<long long> d=conv(rev(res),inv_mod);

	while (d.size()>res.size()-mod.size()+1)  d.pop_back();
	reverse(d.begin(),d.end());
	d=conv(mod,d);

	vector<long long> ret;
	ret.reserve(mod.size()-1);
	for (int x=0;x<mod.size()-1;x++){
		ret.push_back(norm(res[x]-d[x]));
	}

	return ret;
}

vector<long long> linear_reccurance(vector<long long> rec,long long p,int m){
    vector<long long> res,pow;

    for (int x=0;x<rec.size();x++) res.push_back(0),pow.push_back(0);
    res[0]=1;
    pow[1]=1;

    while (p){
        if (p&1) res=mul(res,pow,rec,m);
        pow=mul(pow,pow,rec,m);
        p>>=1;
    }

    return res;
}

int main(){
    scanf("%lld%lld",&n,&k);
    vector<long long> rec;
    for (int x=0;x<=k;x++) rec.push_back(MOD-1);
	rec.push_back(1);
	inv_mod=inv(rev(rec));
    rec=linear_reccurance(rec,n+k+1,MOD);

    printf("%lld\n",rec[k]);
}
