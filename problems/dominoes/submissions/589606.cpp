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
#define g0(a) get<0>(a)
#define g1(a) get<1>(a)
#define g2(a) get<2>(a)
#define g3(a) get<3>(a)
#define dg(x) cout << #x << ": " << x << endl
#define all(x) x.begin(), x.end()
#define flag cout << "HERE" << endl;
#define FASTIO               \
    ios::sync_with_stdio(false); \
	cin.tie(0);              \
    cout.tie(0);
#define prt(x) \
    cout << "Vector " << #x << endl << ":"; \
    for (auto it : x) cout << it << " "; \
    cout << endl;
#define ppr(x) \
    cout << "Pair " << #x << endl << ":";\
    cout << x.first << " " << x.second << endl;
const int maxn = 200000;
const int bsz = 450;
int ht[maxn];
int pos[maxn];
struct dom {
	int st, en, mx;
	
	int endpos() {
		return  pos[en] + ht[en];
	}
    dom() : st(0), en(0), mx(0) {}

	//dom(int ST, int EN, int MX) : st(ST), en(EN), mx(MX) {}
};
vector<deque<dom>> blk(2 * (maxn / bsz + 10)); // index of start, farthest dom reached, highest index reached
vector<dom> v(2 * maxn);

signed main(){
	FASTIO
	int n, q; cin >> n >> q;
	iloop(1, n+1){
		cin >> pos[i] >> ht[i];
		v[i].st = v[i].en = v[i].mx = i;
	}
	jloop(0, n / bsz + 1){
		auto & dq = blk[j];
		for (int i = j * bsz + bsz - 1; i >= j * bsz; i--){
			if (i > n or i == 0) continue;
			
			while (!dq.empty() and v[i].endpos() >= v[dq.front().en].endpos()) {
				v[i].mx = max(v[i].mx, dq.front().mx);
				dq.pop_front();
			}
			if (!dq.empty() and v[i].endpos() >= pos[dq.front().st]) {
				v[i].en = dq.front().en;
				v[i].mx = max(v[i].mx, dq.front().mx);
				dq.pop_front();
				dq.push_front(v[i]);
			}
			else {
				v[i].en = i;
				v[i].mx = max(v[i].mx, i);
				dq.push_front(v[i]);
			}
		}
		/*iloop(1, n+1) {
			cout << v[i].st << " " << v[i].en << " " << v[i].mx << endl;
		}*/
	}
	
	/*cout << endl;
	iloop(1, n+1) {
		cout << v[i].st << " " << v[i].en << " " << v[i].mx << endl;
	}
	cout << endl;*/
	while (q--){
		int ins, a, b; cin >> ins >> a;
		if (ins == 1){
			cin >> b;
			ht[a] = b;
			int cb = a / bsz;
			for (int i = (cb*bsz + bsz - 1); i >= cb * bsz;i--){
				v[i].st = v[i].en = v[i].mx = i;
			}
			blk[cb].clear();
			auto & dq = blk[cb];
			for (int i = (cb*bsz + bsz - 1); i >= cb * bsz;i--){
				if (i > n or i == 0) continue;
				
				while (!dq.empty() and v[i].endpos() >= v[dq.front().en].endpos()) {
					v[i].mx = max(v[i].mx, dq.front().mx);
					dq.pop_front();
				}
				if (!dq.empty() and v[i].endpos() >= pos[dq.front().st]) {
					v[i].en = dq.front().en;
					v[i].mx = max(v[i].mx, dq.front().mx);
					dq.pop_front();
					dq.push_front(v[i]);
				}
				else {
					v[i].en = i;
					v[i].mx = max(v[i].mx, i);
					dq.push_front(v[i]);
				}
			}
			/*cout << endl;
			iloop(1, n+1) {
				cout << v[i].st << " " << v[i].en << " " << v[i].mx << endl;
			}
			cout << endl;*/
		}
 		else{
			int ind = a;
			int reach = 0;
			int prevind = -1;
			while (true){
				//printf("a: ind is %lld\n", ind);
				reach = max(reach, v[ind].endpos());
				ind = v[ind].en;
				reach = max(reach, v[ind].endpos());
				//printf("b: ind is %lld\n", ind);
				int lo = 0, hi = blk[ind / bsz + 1].size() - 1, m, ans = -1;
				auto & ndq = blk[ind / bsz + 1];
				while (lo <= hi){
					m = (lo + hi) / 2;
					if (pos[ndq[m].st] <= reach){
						ans = m;
						lo = m + 1;
					}
					else{
						hi = m - 1;
					}
				}
				if (ans == -1) break;
				ind = ndq[ans].st;
				reach = max(reach, v[ind].endpos());
				//printf("c: ind is %lld\n", ind);
				if (prevind == ind) break;
				prevind = ind;

			}
			cout << v[ind].mx << '\n';
		}
	}
}
