#include <bits//stdc++.h>
//#pragma GCC target("avx2")
//#pragma GCC optimize("O3")
//#pragma GCC optimize("unroll-loops")
using namespace std;
#define ll int
#define iloop(m, h) for (auto i = m; i != h; i += (m < h ? 1 : -1))
#define jloop(m, h) for (auto j = m; j != h; j += (m < h ? 1 : -1))
#define kloop(m, h) for (auto k = m; k != h; k += (m < h ? 1 : -1))
#define pll pair<ll, ll>
#define INF 2000000009
#define MOD1 1000000007
#define MOD2 998244353
#define MOD3 1000000009
const ll MN = 1048576;
ll n, a[MN], q, t1, t2, sz[MN], pre[MN], cnt = 0, hp[MN], pp[MN], pos[MN], dpt[MN];
ll cmd;
ll unpre[MN];
vector<ll> adj[MN];
pll n1, n2, n3, n4;
ll id1, id2, pl;
long long res;
inline int readInt() {
    int x = 0;
    char ch = getchar();
    while (ch < '0' || ch > '9') ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9'){
		x = (x << 3) + (x << 1) + ch - '0';
		ch = getchar_unlocked();
	}
    return x;
}
int cb[20];
inline void print(long long x) {
if (!x) {putchar('0'); return;}
int tm = 0;
while (x) {
cb[tm++] = x%10;
x/=10;
}
while (tm) putchar(cb[--tm] + '0');
}
void dfs1(ll nd, ll pr) {
	sz[nd] = 1;
	if (adj[nd].size() > 1 && adj[nd][0] == pr) swap(adj[nd][0], adj[nd][1]);
	iloop(0, (ll)adj[nd].size()) {
		if (adj[nd][i] == pr) continue;
		dfs1(adj[nd][i], nd);
		sz[nd] += sz[adj[nd][i]];
		if (sz[adj[nd][i]] > sz[adj[nd][0]]) swap(adj[nd][i], adj[nd][0]);
	}
}
void dfs2(ll nd, ll pr) {
	unpre[cnt] = nd;
	pre[nd] = cnt++;
	pp[nd] = pr;
	iloop(0, (ll)adj[nd].size()) {
		if (adj[nd][i] == pr) continue;
		dpt[adj[nd][i]] = dpt[nd] + 1;
		if (i) hp[adj[nd][i]] = adj[nd][i];
		else hp[adj[nd][i]] = hp[nd];
		dfs2(adj[nd][i], nd);
	}
	pos[nd] = cnt - 1;
}
pll v1[2*MN+5], v2[2*MN+5];
inline void cons() {
	iloop(0, n) v1[n+i] = {a[unpre[i]], dpt[unpre[i]]}, v2[n+i] = {a[unpre[i]], -dpt[unpre[i]]};
	iloop(n-1, 0) v1[i] = min(v1[i<<1], v1[i<<1|1]), v2[i] = min(v2[i<<1], v2[i<<1|1]);
}
inline void upd(ll X, ll V) {
	X += n;
	for (v1[X].first = V, v2[X].first = V; X > 1; X >>= 1) v1[X>>1] = min(v1[X], v1[X^1]), v2[X>>1] = min(v2[X], v2[X^1]);
}
inline pll qu(ll S, ll E) {
	E++;
	pll res = {INF, 0};
	for (S += n, E += n; S < E; S >>= 1, E >>= 1) {
		if (S&1) res = min(res, v1[S++]);
		if (E&1) res = min(res, v1[--E]);
	}
	return res;
}
inline pll qu2(ll S, ll E) {
	E++;
	pll res = {INF, 0};
	for (S += n, E += n; S < E; S >>= 1, E >>= 1) {
		if (S&1) res = min(res, v2[S++]);
		if (E&1) res = min(res, v2[--E]);
	}
	return res;
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	n = readInt();
	iloop(0, n) a[i] = readInt();
	iloop(1, n) {
		t1 = readInt(), t2 = readInt();
		t1--, t2--;
		adj[t1].push_back(t2);
		adj[t2].push_back(t1);
	}
	dfs1(0, -1);
	dfs2(0, -1);
	cons();
	q = readInt();
	while (q--) {
		cmd = readInt();
		t1 = readInt();
		t2 = readInt();
		if (cmd == 1) {
			t1--;
			upd(pre[t1], t2);
		}
		else {
			t1--, t2--;
			id1 = dpt[t1], id2 = dpt[t2];
			//cout << id1 << ";;" << id2 << "\n";
			n1 = n2 = n3 = n4 = {INF, 0};
			pl = 0;
			while (hp[t1] != hp[t2]) {
				if (dpt[hp[t1]] > dpt[hp[t2]]) {
					n1 = min(n1, qu(pre[hp[t1]], pre[t1]));
					n2 = min(n2, qu2(pre[hp[t1]], pre[t1]));
					pl += pre[t1] - pre[hp[t1]] + 1;
					t1 = pp[hp[t1]];
				}
				else {
					n3 = min(n3, qu(pre[hp[t2]], pre[t2]));
					n4 = min(n4, qu2(pre[hp[t2]], pre[t2]));
					pl += pre[t2] - pre[hp[t2]] + 1;
					t2 = pp[hp[t2]];
				}
				
			}
			//cout << t1 << " " << t2 << " " << pre[t1] << " " << pre[t2] << " " << pl << "\n";
			if (pre[t1] < pre[t2]) {
				n3 = min(n3, qu(pre[t1], pre[t2]));
				n4 = min(n4, qu2(pre[t1], pre[t2]));
				pl += pre[t2] - pre[t1] + 1;
				t2 = t1;
			}
			else {
				n1 = min(n1, qu(pre[t2], pre[t1]));
				n2 = min(n2, qu2(pre[t2], pre[t1]));
				pl += pre[t1] - pre[t2] + 1;
				t1 = t2;
			}
			t2 = min({n1.first, n2.first, n3.first, n4.first});
			//cout << n1.first << "'" << n1.second << "'" << n2.first << "'" << n2.second << " ";
res = t2;
res *= pl;
			if (t2&1) {
				if (n4.first == t2) res += id2 + n4.second;
				else res += id2 - (dpt[t1]<<1) + n1.second;
			}
			else {
				//cout << id1 << "," << n2.second << ";";
				if (n2.first == t2) res += id1 + n2.second;
				else res += id1 - (dpt[t1]<<1) + n3.second;
			}
print(res);
putchar(10);
		}
	}
}

