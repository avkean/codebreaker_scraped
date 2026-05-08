#include <cassert>
#include <cstdio>
#include <cstdlib>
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
	int n,m; cin>>n>>m;
	if (n==1){
		FOR(i,n){
			FOR(j,m) cout<<9;
			cout<<"\n";
		}
	}
	else if (m<=3){
		FOR(i,n){
			FOR(j,m) cout<<9;
			cout<<"\n";
		}
	}
	else{
		FOR(i,n){
			FOR(j,m) cout<<9;
			cout<<"\n";
		}
	}
	return 0;
}