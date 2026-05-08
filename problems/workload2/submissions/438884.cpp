#include <iostream>
#include <map>
#include <vector>
#include <climits>
#include <stack>
#include <string>
#include <queue>
#include <algorithm>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <cmath>
#include <cctype>
#include <bitset>
#include <iomanip>
#include <cstring>
#include <numeric>
using namespace std;

#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

const int BLK=200;

struct quer{
	int l, r, i, t;
};

pii vect[40005];
int psum[40005], ans[40005], pl[40005], pr[40005], nl[40005], nr[40005], id[40005];
quer queries[40005];

bool custom(quer a, quer b){
	if (a.r/BLK!=b.r/BLK)return a.r<b.r;
	else if (a.l/BLK!=b.l/BLK)return a.l<b.l;
	return a.t<b.t;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, q, t=0, m=0, a, b, c, d, l=0, r=0;
	cin>>n>>q;
	for (int i=1; i<=n; ++i)cin>>vect[i].fi>>vect[i].se;
	while (q--){
		cin>>a;
		if (a==1)cin>>b>>c, queries[m]={b, c, m++, t};
		else{
			cin>>b>>c>>d;
			pl[t]=vect[b].fi, pr[t]=vect[b].se, nl[t]=c, nr[t]=d, id[t]=b;
			vect[b]=mp(c, d);
			++t;
		}
	}
	++psum[vect[0].fi], --psum[vect[0].se+1];
	sort(queries, queries+m, custom);
	for (int i=1; i<=m; ++i){
		auto c=queries[i];
		while (r<c.r)++r, ++psum[vect[r].fi], --psum[vect[r].se+1];
		while (r>c.r)--psum[vect[r].fi], ++psum[vect[r].se+1], --r;
		while (l<c.l)--psum[vect[l].fi], ++psum[vect[l].se+1], ++l;
		while (l>c.l)--l, ++psum[vect[l].fi], --psum[vect[l].se+1];
		while (t>c.t){
			--t;
			vect[id[t]].fi=pl[t];
			vect[id[t]].se=pr[t];
			if (id[t]<=r&&id[t]>=l)++psum[pl[t]], --psum[pr[t]+1], --psum[nl[t]], ++psum[nr[t]+1];
		}
		while (t<c.t){
			vect[id[t]].fi=nl[t];
			vect[id[t]].se=nr[t];
			if (id[t]<=r&&id[t]>=l)--psum[pl[t]], ++psum[pr[t]+1], ++psum[nl[t]], --psum[nr[t]+1];
			++t;
		}
		for (int i=0, ss=0; i<=40000; ++i)ss+=psum[i], ans[c.i]=max(ans[c.i], ss);
	}
	for (int i=0; i<m; ++i)cout<<ans[i]<<"\n";
}
