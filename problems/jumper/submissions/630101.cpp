#include <cstdio>
#include <stdio.h>
#include <stdbool.h>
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
#include <cassert>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

const int MOD = (1ll<<32ll);

struct trio{
	int x, y, i;
};

int n, k, p, ans=0;
vector<int> dsu, val, valn;

int expo(int a, int b){
	int res=1;
	for (;b;b>>=1){
		if (b&1)res=(res*a)%MOD;
		a=(a*a)%MOD;
	}
	return res;
}

int fp(int a){
	if (dsu[a]==-1)return a;
	return dsu[a]=fp(dsu[a]);
}

void merge(int a, int b){
	a=fp(a), b=fp(b);
	if (a==b)return;
	ans=(ans+val[a]*valn[b])%MOD;
	ans=(ans+val[b]*valn[a])%MOD;
	val[b]=(val[a]+val[b])%MOD;
	valn[b]=(valn[a]+valn[b])%MOD;
	dsu[a]=b;
}

bool custom(trio a, trio b){
	return a.x+a.y<b.x+b.y;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n>>k>>p;
	dsu.resize(n, -1);
	val.resize(n);
	valn.resize(n);
	for (int i=0; i<n; ++i)val[i]=expo(p, i), valn[i]=expo(p, i*n), ans=(ans+expo(p, i*n+i))%MOD;
	vector<trio> vect(n);
	for (int i=0; i<n; ++i)cin>>vect[i].x>>vect[i].y, vect[i].i=i;
	sort(vect.begin(), vect.end(), custom);
	set<pii> s;
	for (int i=0, p=0; i<n; ++i){
		while (vect[p].x+vect[p].y+k<vect[i].x+vect[i].y)s.erase(mp(vect[p].y-vect[p].x, vect[p].i)), ++p;
		auto it=s.lower_bound(mp(vect[i].y-vect[i].x, LLONG_MIN/2));
		if (it!=s.end()&&it->fi<=vect[i].y-vect[i].x+k)merge(it->se, vect[i].i);
		it=s.lower_bound(mp(vect[i].y-vect[i].x-k, LLONG_MIN/2));
		if (it!=s.end()&&it->fi<=vect[i].y-vect[i].x)merge(it->se, vect[i].i);
		s.insert(mp(vect[i].y-vect[i].x, vect[i].i));
	}
	cout<<(ans+MOD)%MOD;
}