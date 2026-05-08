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
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
#define mp(a,b) make_pair(a,b)
typedef long long LL;
typedef long double LD;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

signed main(){
	string s; cin>>s;
	LL n=SZ(s), cnt=0;
	vector<PLL> v;
	FOR(i,n){
		if (s[i]!='0'){
			cnt++;
			v.push_back(mp(s[i]-'0',n-1-i));
		}
	}
	
	cout<<cnt<<"\n";
	for (PLL p:v){
		cout<<p.A;
		FOR(i,p.B) cout<<"0";
		cout<<" ";
	}
	return 0;
}