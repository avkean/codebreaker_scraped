#include <bits/stdc++.h>
using namespace std;
#define iloop(x, n) for (long long i = x; i < n; ++i)
#define jloop(x, n) for (long long j = x; j < n; ++j)
#define kloop(x, n) for (long long k = x; k < n; ++k)
#define dloop(x, n) for (long long d = x; d >= n; --d)
#define ll long long
#define pll pair<long long, long long>
#define pii pair<int, int>
#define iii tuple<int, int, int>
#define vi vector<int>
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define int long long
#define endl '\n'
#define g0(a) get<0>(a)
#define g1(a) get<1>(a)
#define g2(a) get<2>(a)
#define g3(a) get<3>(a)
#define dg(x) cout << #x << ": " << x << endl
#define all(x) x.begin(), x.end()
#define FASTIO               \
    ios::sync_with_stdio(false); \
	cin.tie(0);              \
    cout.tie(0);

const int maxn = 300005;

int n, m;
vector<vector<iii>> al(300005);
vector<vector<iii>> rev(300005);
int wo[300005];
int wi[300005];
int prof[300005];
int32_t main(){
	FASTIO
	cin >> n >> m;
	iloop(0, m){
		int a, b, w, r; cin >> a >> b >> w >> r;
		al[a].pb({b, w, r});
		rev[b].pb({a, w, r});
	}
	priority_queue<pll, vector<pll>, greater<pll>> pq;
	// cost without traffic lights, node;
	fill(wo, wo + maxn, 1e15);
	fill(wi, wi + maxn, 1e15);
	fill(prof , prof + maxn, 1e15);
	wo[n] = wi[n] = prof[n] = 0;

	pq.push({0, n});
	while (!pq.empty()){
		auto cur = pq.top(); pq.pop();
		// if ideal situation has been calculated
		if (prof[cur.s] < cur.f) continue;
		prof[cur.s] = (wi[cur.s] < wo[cur.s] ? wo[cur.s] - 1 : wo[cur.s]);
		for (auto ed : rev[cur.s]){
			int to = g0(ed), wt = g1(ed);
			if (g2(ed)){
				wi[to] = min(wt + prof[cur.s], wi[to]);
			}
			else {
				wo[to] = min(wt + prof[cur.s], wo[to]);
			}
			int cand = (wi[to] < wo[to] ? wo[to] - 1 : wo[to]);
			if (cand < prof[to]) {
				prof[to] = cand;
				pq.push({prof[to], to}); // pq.push(prof[to]) instead? 
			}
		}
	}
	cout << prof[1];
}
