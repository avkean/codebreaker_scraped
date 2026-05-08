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
    FAST;
    LL q; cin>>q;
    
    vector<LL> pref, mpref;
    LL cur=0;
    
    while(q--){
		LL t; cin>>t;
		if (t==1){
			char c; cin>>c;
			if (c=='(') cur++;
			else cur--;
			
			pref.push_back(cur);
			if (mpref.empty()) mpref.push_back(cur);
			else mpref.push_back(min(mpref.back(),cur));
		}
		else{
			pref.pop_back();
			mpref.pop_back();
			
			if (pref.empty()) cur=0;
			else cur=pref.back();
		}
		
		if (cur==0 && (mpref.empty() || mpref.back()>=0)) cout<<"YES\n";
		else cout<<"NO\n";
	}
    return 0;
}