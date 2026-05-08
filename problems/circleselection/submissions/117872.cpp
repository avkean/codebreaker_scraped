#include <bits/stdc++.h>
using namespace std;
 
typedef long long ll;
//~ #define int ll
typedef pair<int,int> pi;
typedef vector <int> vi;
#define FOR(i,s,e) for(int i=s;i<=int(e);++i)
#define DEC(i,s,e) for(int i=s;i>=int(e);--i)
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define aFOR(i,x) for (auto i: x)
#define fast ios_base::sync_with_stdio(false),cin.tie(0)

#define maxn 300010
//~ #define getchar_unlocked _getchar_nolock

int N,X[maxn],Y[maxn],R[maxn],ans[maxn],x[maxn],y[maxn];
bool del[maxn];
map <pi, vi> mp;
void grid(int len){
	mp.clear();
	FOR(i,1,N) if (!del[i]){
		x[i] = X[i] / len; y[i] = Y[i] / len;
		mp[pi(x[i],y[i])].pb(i);
	}
}
inline bool check(int i,int j){ // check for overlap
	ll distsq = ll(X[i] - X[j]) * ll(X[i] - X[j]) + ll(Y[i] - Y[j]) * ll(Y[i]-Y[j]);
	return distsq <= ll(R[i] + R[j]) * ll(R[i] + R[j]);
}

int32_t main(){
    fast;
    cin >> N;
    FOR(i,1,N){
		cin >> X[i] >> Y[i] >> R[i];
	}
	vi v; FOR(i,1,N) v.pb(i);
	sort(all(v), [](int i,int j){
		if (R[i] != R[j]) return R[i] > R[j];
		return i < j;
	});
	
	int gridsz = R[v[0]]; grid(gridsz);
	aFOR(i,v) if (!del[i]){
		bool changed = (gridsz / 2 >= R[i]);
		while (gridsz / 2 >= R[i]) gridsz /= 2;
		if (changed) grid(gridsz);
		 //~ if (gridsz > 2 * R[i]){
			//~ gridsz = R[i];
			//~ grid(gridsz);
		//~ }
		
		//~ int x = X[i] / gridsz, y = Y[i] / gridsz;
		
		FOR(nx,x[i]-2,x[i]+2) FOR(ny,y[i]-2,y[i]+2){
			if (!mp.count(pi(nx,ny))) continue;
			vi v2;
			aFOR(j, mp[pi(nx,ny)]){
				if (check(i,j)){
					del[j] = 1; ans[j] = i;
				}else v2.pb(j);
			}
			mp[pi(nx,ny)] = v2;
		}
	} 
	
	FOR(i,1,N) cout << ans[i] << ' ';	
}
