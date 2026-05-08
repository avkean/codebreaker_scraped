#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <limits.h>
#include <set>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <deque>
#include <map>
#include <chrono>
#include <random>
#include <bitset>
#include <tuple>
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
#define mp(a,b) make_pair(a,b)
typedef long long LL;
typedef long double LD;
typedef unsigned long long ULL;
typedef unsigned __int128 U128;
typedef __int128 I128;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

signed main(){
	FAST;
	LL n,s; cin>>n>>s;
	vector<LL> v(n);
	FOR(i,n) cin>>v[i];
	sort(v.begin(),v.end(),greater<LL>());
	
	while(s--){
		LL m,c; cin>>m>>c;
		vector<LL> nv;
		nv.reserve(n);
		
		vector<LL> tmp;
		FOR(i,c) tmp.push_back(v[i]-m);
		int pt1=c, pt2=0;
		
		while (pt1<n || pt2<c){
			if (pt1==n){
				nv.push_back(tmp[pt2]);
				pt2++;
			}
			else if (pt2==c){
				nv.push_back(v[pt1]);
				pt1++;
			}
			else{
				LL x1=v[pt1], x2=tmp[pt2];
				if (x1>x2){
					nv.push_back(x1);
					pt1++;
				}
				else{
					nv.push_back(x2);
					pt2++;
				}
			}
		}
		swap(v,nv);
	}
	FOR(i,n) cout<<v[i]<<" ";
	return 0;
}