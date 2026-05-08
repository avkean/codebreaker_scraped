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
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
typedef long long LL;
typedef long double LD;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

const LL MAXN=18;
LL adj[MAXN][MAXN];
LL dp[(1<<18)][18];
LL ans[(1<<18)];

signed main(){
	FAST;
	int n; cin>>n;
	FOR(i,n) {
		FOR(j,n) {
			int id; cin>>id;
			id--;
			adj[i][id] = 1;
			if (id==i){
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				break;   
			}
		}
	}
	
	/*FOR(i,n){
		FOR(j,n) cout<<adj[i][j]<<" ";
		cout<<'\n';
	}*/
	
	ans[0]=1;
	FOR(i,n) dp[(1<<i)][i]=1;
	
	FOR(i,n) {
        FR(mask,(1 << i),(1 << (i + 1))) {
            FOR(last, i+1) {
                if (!(mask & (1 << last))) continue;
                LL val = dp[mask][last];

                FOR(k, i)
                    if (!(mask & (1 << k)) && adj[last][k])
                        dp[mask | (1 << k)][k] += val;

                if (adj[last][i]) ans[mask] += val;
            }

            FR(k,i+1,n) dp[mask | (1 << k)][k] += ans[mask];
        }
    }
	
	//FOR(i,(1<<n)) cout<<ans[i]<<'\n';
	
	LL q; cin>>q;
	FOR(zzz,q){
		string s; cin>>s;
		LL msk=0;
		FOR(i,n) if(s[i]=='H') msk|=(1<<i);
	
		LL res=ans[msk];
		res*=ans[((1LL<<n)-1)^msk];
		cout<<res<<'\n';
		//cout<<ans[msk]<<" "<<ans[(1<<n)-1-msk]<<'\n';
	}
	return 0;
}
