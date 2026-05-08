#include "toxic2.h"
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
#define ll int
typedef pair<int,int> pi;
typedef pair<ll,ll> pill;
typedef vector <int> vi;
typedef vector <pi> vpi;
typedef pair<pi, ll> pii;
typedef set <ll> si;
typedef long double ld;
#define f first
#define s second
#define mp make_pair
#define FOR(i,s,e) for(int i=s;i<=int(e);++i)
#define DEC(i,s,e) for(int i=s;i>=int(e);--i)
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define lbd(x, y) lower_bound(all(x), y)
#define ubd(x, y) upper_bound(all(x), y)
#define aFOR(i,x) for (auto i: x)
#define mem(x,i) memset(x,i,sizeof x)
#define fast ios_base::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define INF (ll)1e18
#define MOD 1000000007
typedef pair <vi, int> pvi;
typedef pair <int,pi> ipi;
typedef vector <pii> vpii;
typedef pair <pi,pi> pipi;
#define maxn 1010
int anss[maxn];

int find_pair_toxic(int a,int b){
	// find toxic between different typed a and b
	vi v = {a,b,b};
	vi res = query_machine(v);
	if (res.back() == 2){
		anss[b] = 1; anss[a] = 0; return b;
	}else{
		anss[a] = 1; anss[b] = 0; return a;
	}
}
int find_toxic(int l,int r){
	vi q;
	FOR(i,l,r-1){
		q.pb(i); q.pb(i);
	}
	q.pb(r);
	vi res = query_machine(q);
	res.insert(res.begin(),q.size());
	res.pb(res.back());
	vi fi_deri;
	FOR(j,0,res.size()-2) fi_deri.pb(res[j] - res[j+1]);
	//~ aFOR(j,fi_deri) cout << j << ' ';
	//~ cout << '\n';
	
	FOR(j,0,fi_deri.size()-2) if (fi_deri[j] % 2 != fi_deri[j+1] % 2){
		if ((j+1) % 2 == 0) return l+(j+1)/2;
		else return r-(j)/2-1;
	}
	if (res.back() < q.size()) return l;
	return -1;
}
void determine_type(int n) {
	mem(anss, -1);
	//~ int tot_num = query_range(0,n-1);
	//~ int tox = find_toxic(0,n-1);
	int tox = find_toxic(0,499);
	if (tox == -1){
		FOR(i,1,499) anss[i] = 2;
		tox = find_toxic(500,999);
	}
	if (tox == -1){
		tox = find_pair_toxic(0,999);
		if (tox <= 499){
			FOR(i,0,499) anss[i] = 1;
			FOR(i,500,999) anss[i] = 0;
		}else{
			FOR(i,0,499) anss[i] = 0;
			FOR(i,500,999) anss[i] = 1;
		}
	}
	anss[tox] = 1;
	//~ cerr << "TOXIC: " << tox << '\n';
	//~ return;
	vi q, ocur, ecur;
	int t = 0;
	int curlen = 1, k = 0, maxk = 10, mxsz = 37;
	//~ n = 1000;
	FOR(i,0,n) if (anss[i] == -1 || i == n){
		if (q.size() + (curlen+1)*(1<<k) > 1000 || i == n){
			t++;
			
			int num = ocur.size();
			aFOR(j, ecur) num += (j != -1);
			if (num == 0) continue;
			bool spec = 0;
			if (num == 49 && i < n){ // random optimization to +1
				//~ // looks like 1T...T(36)T
				//~ // make into (19)T1T...T(20)
				
				FOR(_,1,17) q.pop_back();
				q.insert(q.begin(), tox);
				FOR(_,1,19) q.insert(q.begin(), i);
				spec = 1;
			}
			//~ cerr << "QRY: " << num << ' ' << q.size() << '\n';
			//~ cerr << num << '\n';
			//~ aFOR(j,q) cerr << j << ' ';
			//~ cerr << '\n';
			
			vi res = query_machine(q);
			//~ cerr << "RES: ";
			//~ aFOR(j,res) cerr << j << ' ';
			//~ cerr << '\n';
			//~ aFOR(j,ocur) cout << j << ' ';
			//~ cout << '\n';
			//~ aFOR(j,ecur) cout << j << ' ';
			//~ cout << '\n';
			int diff = 0;
			
			res.insert(res.begin(),q.size());
			res.pb(res.back());
			vi fi_deri, se_deri;
			FOR(j,0,res.size()-2) fi_deri.pb(res[j] - res[j+1]);
			FOR(j,0,fi_deri.size()-2) se_deri.pb(fi_deri[j] - fi_deri[j+1]);
			if (spec){
				//~ cout << 'a' << q.back() << ' ' << q[0] << '\n';
				anss[q.back()] = (19 >= fi_deri.size() || fi_deri[19] % 2 == 0);
				anss[q[0]] = (18 >= fi_deri.size() || (fi_deri[18] - !anss[q.back()]) % 2 == 0);
				diff = !anss[q.back()] + !anss[q[0]];
				//~ cout << anss[q.back()] << ' ' << anss[q[0]] << '\n';
			}
			FOR(j,0,ocur.size()-1){
				if (j >= fi_deri.size()) anss[ocur[j]] = 1;
				else anss[ocur[j]] = ((fi_deri[j] - diff) % 2 == 0);
			}
			for (int j = 0; maxk*j < ecur.size(); j++){
				
				FOR(k,0,maxk-1) if (maxk*j + k < ecur.size() && ecur[maxk*j+k] != -1){
					int idx = maxk*j + k;
					if (j >= se_deri.size()) anss[ecur[idx]] = 1;
					else{
						int amt = se_deri[j] - (j < ocur.size() ? !anss[ocur[j]] : 0)
										- (j + 1 < ocur.size() ? !anss[ocur[j+1]] : 0);
						amt /= 2;
						anss[ecur[idx]] = !bool(amt & (1<<k));
					}
				}
			}
			if (spec){
				//~ cout << q.back() << ' ' << q[0] << '\n';
				anss[q.back()] = (19 >= fi_deri.size() || fi_deri[19] % 2 == 0);
				anss[q[0]] = (18 >= fi_deri.size() || (fi_deri[18] - !anss[q.back()]) % 2 == 0);
				diff = !anss[q.back()] + !anss[q[0]];
				//~ cout << anss[q.back()] << ' ' << anss[q[0]] << '\n';
			}
			
			q.clear(); ocur.clear();
			ecur.clear(); curlen = 1; k = 0;
			
			if (spec)continue;
		}
		//~ cout << curlen << ' ' << k << '\n';
		FOR(_,0,(1<<k)-1){
			FOR(j,0,curlen-1) q.pb(i);
			q.pb(tox);
		}
		
		if (curlen % 2 == 1) ocur.pb(i);
		else ecur.pb(i);
		
		if (curlen % 2 == 1) curlen++;
		else{
			k++;
			if ((1<<k)*(curlen+1) > mxsz){
				while (k < maxk){
					ecur.pb(-1); k++;
				}
				k = 0; curlen++;
			}
		}
	}
	//~ assert(t <= 23);
	FOR(i,0,n-1) if (anss[i] == 2) anss[i] = anss[0];
	//~ cout << "ANS: ";
	//~ FOR(i,0,n-1) cout << anss[i] << ' ';
	vector <char> ch_anss;
	FOR(i,0,n-1) ch_anss.pb((anss[i] ? 'T' : 'R'));
	//~ aFOR(j,ch_anss) cout << j;
	answer_type(ch_anss);
}
