#include <cstdio>
#include <cstdlib>
#include <vector>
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
#include <deque>
#include <map>
#include <chrono>
#include <random>
#include <bitset>
#include <tuple>
#include <cassert>
#define SZ(x) (LL)(x.size())
#define FR(i,a,b) for(LL i=(a);i<(b);++i)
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
typedef std::pair<LD,LD> PLD;
using namespace std;

//#boxes is decreasing
//if we pop melons over, time complexity is #boxes*(n) passes st3?
//<= 10 melon in box. can figure out which melons to move quickly?
//(a1, a2, ..., ak1), (ak1+1, ak1+2, ..., ak2)
//if we get rid of a1, a2..., ak1, ans is same as initial?
//each update -> we record for all n diff start points whats the answer
//time needed to get all n recorded? idk we can try first

const LL MAXN=2e5+5;
LL a[MAXN];
LL st[MAXN][2]; //answer when first is a

signed main(){
	FAST;
	LL n,l; cin>>n>>l;
	
	vector<LL> p(n+1);
	p[0]=0;
	
	FR(i,1,n+1){
		cin>>a[i];
		p[i]=p[i-1]+a[i];
	}
	
	set<LL> s; //set of starts left to find
	FR(i,1,n+1) s.insert(i);
	
	while(!s.empty()){
		vector<PLL> v;
		vector<LL> t;
		LL f=*s.begin(), tmp=-1;

		LL i=f;
		while (i<=n) {
			if (!s.count(i)) {
				tmp=i;
				break;
			}

			LL tar=p[i-1]+l;
			LL j=upper_bound(p.begin(), p.end(), tar)-p.begin()-1;
			v.push_back(mp(i,j));
			t.push_back(i);
			i=j+1;
		}

		//cout<<"PAIRS: ";
		//for (PLL x:v) cout<<x.A<<" "<<x.B<<"\n";
		
		FOR(i,SZ(t)){
			s.erase(t[i]);
			if (tmp==-1){
				st[t[i]][0]=SZ(v)-i;
				st[t[i]][1]=p[v.back().B]-p[v.back().A-1];
			}
			else{
				st[t[i]][0]=SZ(v)-i+st[tmp][0];
				st[t[i]][1]=st[tmp][1];
			}
		}
	}
	
	FR(i,1,n+1) cout<<st[i][0]<<" "<<st[i][1]<<"\n";
	return 0;
}