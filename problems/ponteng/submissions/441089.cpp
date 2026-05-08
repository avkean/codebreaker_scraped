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

#define int long long
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

struct trio{
	int l, r, i;
};

const int MOD = 1e9+7, BLK=316;

vector<int> fact;

bool custom(trio a, trio b){
	if (a.r/BLK==b.r/BLK)return a.l<b.l;
	return a.r/BLK<b.r/BLK;
}

int inv(int num){
	int p=MOD, res=1, y=0;
	while (num>1){
		int q=num/p, t=p;
		p=num%p, num=t, t=y, y=res-q*y, res=t;
	}
	if (res<0)res+=MOD;
	return res;
}

int ncr(int n, int r){
	return (fact[n]*inv(fact[r]*fact[n-r])%MOD)%MOD;
}

int32_t main(){
	int n, m, k, q, l=1, r=1, res=2;
	cin>>n>>m>>k;
	vector<int> vect(n+1), count(m+1, 0), mult(n+1, 1), div(n+1, 1);
	fact.resize(n+1, 1);
	for (int i=1; i<=n; ++i)cin>>vect[i], fact[i]=(fact[i-1]*i)%MOD;
	for (int i=1; i<=k; ++i)mult[i]=(2*mult[i-1])%MOD, div[i]=inv(mult[i]);
	for (int i=k+1; i<=n; ++i)mult[i]=(2*mult[i-1]-ncr(i-1, k)+MOD)%MOD, div[i]=inv(mult[i]);
	cin>>q;
	vector<int> ans(q);
	vector<trio> queries(q);
	for (int i=0; i<q; ++i)cin>>queries[i].l>>queries[i].r, queries[i].i=i;
	sort(queries.begin(), queries.end(), custom);
	++count[vect[1]];
	for (auto c:queries){
		while (r<c.r){
			++r;
			res=(res*div[count[vect[r]]])%MOD;
			++count[vect[r]];
			res=(res*mult[count[vect[r]]])%MOD;
		}
		while (r>c.r){
			res=(res*div[count[vect[r]]])%MOD;
			--count[vect[r]];
			res=(res*mult[count[vect[r]]])%MOD;
			--r;
		}
		while (l<c.l){
			res=(res*div[count[vect[l]]])%MOD;
			--count[vect[l]];
			res=(res*mult[count[vect[l]]])%MOD;
			++l;
		}
		while (l>c.l){
			--l;
			res=(res*div[count[vect[l]]])%MOD;
			++count[vect[l]];
			res=(res*mult[count[vect[l]]])%MOD;
		}
		ans[c.i]=res;
	}
	for (auto a:ans)cout<<a<<"\n";
}
