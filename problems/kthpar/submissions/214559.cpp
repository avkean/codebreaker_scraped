#include <bits/stdc++.h>
using namespace std;
#define pii pair<int, int>
#define ti3 tuple<int, int, int>
#define int long long
// My feelings are growing like a balloon, feels like I’m floating in the sky  ~ Song Hayoung, Think of You

const long long mod = (119 << 23) + 1, root = 62; // = 998244353

long long modpow(long long b, long long e) {
	long long ans = 1;
	for (; e; b = b * b % mod, e /= 2)
		if (e & 1) ans = ans * b % mod;
	return ans;
}
// For p < 2^30 there is also e.g. 5 << 25, 7 << 26, 479 << 21
// and 483 << 21 (same root). The last two are > 10^9.
typedef vector<long long> vl;
void ntt(vl &a) {
	int n = a.size(), L = 31 - __builtin_clz(n);
	static vl rt(2, 1);
	for (static int k = 2, s = 2; k < n; k *= 2, s++) {
		rt.resize(n);
		long long z[] = {1, modpow(root, mod >> s)};
		for(int i = k; i < 2*k; i++) rt[i] = rt[i / 2] * z[i & 1] % mod;
	}
	vector<int> rev(n);
	for (int i = 0; i < n; i++) rev[i] = (rev[i / 2] | (i & 1) << L) / 2;
	for (int i = 0; i < n; i++) if (i < rev[i]) swap(a[i], a[rev[i]]);
	for (int k = 1; k < n; k *= 2)
		for (int i = 0; i < n; i += 2 * k) for (int j = 0; j < k; j++) {
			long long z = rt[j + k] * a[i + j + k] % mod, &ai = a[i + j];
			a[i + j + k] = ai - z + (z > ai ? mod : 0);
			ai += (ai + z >= mod ? z - mod : z);
		}
}
vl conv(const vl &a, const vl &b) {
	if (a.empty() || b.empty()) return {};
	int s = a.size() + b.size() - 1, B = 32 - __builtin_clz(s), n = 1 << B;
	int inv = modpow(n, mod - 2);
	vl L(a), R(b), out(n);
	L.resize(n), R.resize(n);
	ntt(L), ntt(R);
	for (int i = 0; i < n; i++) out[-i & (n - 1)] = (long long)L[i] * R[i] % mod * inv % mod;
	ntt(out);
	return {out.begin(), out.begin() + s};
}
// when you don't want to mod but ntt mods, so you do stuff like this to not mod
vl conv2(const vl &a, const vl &b){
	vl a0=a,a1=a;
	for (auto &it:a0) it&=1023;
	for (auto &it:a1) it>>=10;
	
	a0=conv(a0,b);
	a1=conv(a1,b);
	for (int x=0; x < a0.size(); x++) a0[x]+=a1[x]<<10;
	return a0;
}
int sz[500005];
bool vis[500005];
int origp[500005];
int ans[500005];
int gcent;
vector<int> adjlist[500005];
void subtree(int x, int p, int lvl, int d, vector<int>& countDepths){
    if (lvl == -1){
        origp[x] = p;
    } else if (lvl > 0){
        if (countDepths.size() <= d) countDepths.push_back(1);
        else countDepths[d]++;
    }
    sz[x] = 1;
    for (auto i : adjlist[x]) if (i != p && !vis[i]){
        if (lvl > 0 && i == origp[gcent]) subtree(i, x, 0, d+1, countDepths);
        else subtree(i, x, lvl, d+1, countDepths);
        sz[x] += sz[i];
    }
}
int find_cent(int x, int p, int csz){
    for (auto i : adjlist[x]) if (i != p && !vis[i]){
        if (sz[i] > csz/2) return find_cent(i, x, csz);    
    }
    return x;
}
void decomp(int x){
    int cent = find_cent(x, -1, sz[x]);
    vis[cent] = true;
    gcent = cent;
    vector<int> a1;
    subtree(cent, -1, 1, 0, a1);
    
    vector<int> a2;
    int curr = cent;
    a2.push_back(curr);
    while (!vis[origp[curr]]){
        curr = origp[curr];
        a2.push_back(curr);
    }
    
    a1 = conv2(a2, a1);
    for (int i = 0; i < a1.size(); i++) ans[i] += a1[i];
    for (auto i: adjlist[cent]) if (!vis[i]) {
        decomp(i);
    }
}
vector<int> dummy;
main(){
    ios_base::sync_with_stdio(0); cin.tie(0);
    int n, q; cin >> n >> q;
    for (int i = 0; i < n-1; i++){
        int a, b; cin >> a >> b;
        adjlist[a].push_back(b);
        adjlist[b].push_back(a);
    }
    subtree(1, 0, -1, 0, dummy);
    vis[0]=1;
    decomp(1);
    while(q--){
        int x; cin >> x; cout << ans[x] << '\n';
    }
}