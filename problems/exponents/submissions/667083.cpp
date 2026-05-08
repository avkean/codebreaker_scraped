#include <bits/stdc++.h>
using namespace std;
const int MAXN = 300005;
int arr[MAXN], lg[MAXN], clg[MAXN], sp[MAXN][19], ans[MAXN], p[MAXN], rnk[MAXN], lvl[MAXN], st[MAXN], en[MAXN], prv[MAXN], nxt[MAXN], pfw[MAXN], sfw[MAXN];
vector<int> idv[MAXN];
vector<tuple<int, int, int>> qv[MAXN];
int nums, queries;
int spquery(int l, int r){
	int pwr = lg[r - l + 1];
	return max(sp[l][pwr], sp[r - (1 << pwr) + 1][pwr]);
}
int root(int x){
	if (p[x] == -1) return x;
	return p[x] = root(p[x]);
}
void join(int a, int b){
	int ra = root(a), rb = root(b);
	if (rnk[ra] > rnk[rb]) swap(ra, rb);
	p[ra] = rb;
	if (rnk[ra] == rnk[rb]) rnk[rb]++;
	lvl[rb] = max(lvl[ra], lvl[rb]);
	st[rb] = min(st[ra], st[rb]);
	en[rb] = max(en[ra], en[rb]);
}
void update(int *fw, int x, int v){
	while (x <= nums){
		fw[x] += v;
		x += (x & (-x));
	}
}
int query(int *fw, int x){
	int ans = 0;
	while (x){
		ans += fw[x];
		x -= (x & (-x));
	}
	return ans;
}
int rquery(int *fw, int l, int r){
	return query(fw, r) - query(fw, l - 1);
}
int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cin >> nums >> queries;
	vector<int> disc;
	for (int i = 1; i <= nums; i++){
		int x; cin >> x;
		arr[i] = x;
		disc.push_back(x);
	}
	sort(disc.begin(), disc.end());
	disc.resize(distance(disc.begin(), unique(disc.begin(), disc.end())));
	lg[1] = clg[1] = 0;
	for (int i = 2; i <= nums; i++){
		lg[i] = lg[i >> 1] + 1;
		clg[i] = clg[(i + 1) >> 1] + 1;
	}
	for (int i = 1; i <= nums; i++){
		int id = lower_bound(disc.begin(), disc.end(), arr[i]) - disc.begin();
		sp[i][0] = id;
		idv[id].push_back(i);
	}
	for (int k = 1; k <= 18; k++)
		for (int i = nums + 1 - (1 << k); i >= 1; i--)
			sp[i][k] = max(sp[i][k - 1], sp[i + (1 << (k - 1))][k - 1]);
	for (int q = 0; q < queries; q++){
		int l, r; cin >> l >> r;
		qv[spquery(l, r)].push_back({l, r, q});
	}
	for (int i = 1; i <= nums; i++){
		p[i] = -1; lvl[i] = arr[i]; st[i] = en[i] = i; prv[i] = i - 1; nxt[i] = i + 1;
	}
	int dsz = disc.size();
	for (int i = 0; i < dsz; i++){
		for (int x : idv[i]){
			if (x != 1 && arr[x - 1] <= arr[x]){
				int rt = root(x - 1);
				if (lvl[rt] < disc[i]){
					int mrg = 1 << min(20, disc[i] - lvl[rt]);
					int str = st[rt];
					for (int cnt = 0, curr = str; curr <= en[rt]; cnt++, curr = nxt[curr]){
						if (cnt == mrg){
							cnt = 0; nxt[str] = curr; str = curr;
						}
						if (cnt) update(pfw, curr, -1);
					}
					nxt[str] = en[rt] + 1;
					str = en[rt];
					for (int cnt = 0, curr = str; curr >= st[rt]; cnt++, curr = prv[curr]){
						if (cnt == mrg){
							cnt = 0; prv[str] = curr; str = curr;
						}
						if (cnt) update(sfw, curr, -1);
					}
					prv[str] = st[rt] - 1;
				}
				join(x - 1, x);
			}
			if (x != nums && arr[x + 1] < arr[x]){
				int rt = root(x + 1);
				int mrg = 1 << min(20, disc[i] - lvl[rt]);
				int str = st[rt];
				for (int cnt = 0, curr = str; curr <= en[rt]; cnt++, curr = nxt[curr]){
					if (cnt == mrg){
						cnt = 0; nxt[str] = curr; str = curr;
					}
					if (cnt) update(pfw, curr, -1);
				}
				nxt[str] = en[rt] + 1;
				str = en[rt];
				for (int cnt = 0, curr = str; curr >= st[rt]; cnt++, curr = prv[curr]){
					if (cnt == mrg){
						cnt = 0; prv[str] = curr; str = curr;
					}
					if (cnt) update(sfw, curr, -1);
				}
				prv[str] = st[rt] - 1;
				join(x, x + 1);
			}
			update(pfw, x, 1); update(sfw, x, 1);
		}
		for (auto [l, r, qid] : qv[i]){
			int foc = *lower_bound(idv[i].begin(), idv[i].end(), l);
			int tot = rquery(pfw, foc, r) + rquery(sfw, l, foc - 1);
			ans[qid] = disc[i] + clg[tot];
		}
	}
	for (int q = 0; q < queries; q++) cout << ans[q] << '\n';
}