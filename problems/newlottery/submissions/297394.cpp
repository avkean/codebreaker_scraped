#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
#define mp make_pair
#define pb push_back
#define LL_MAX LONG_LONG_MAX
#define LL_MIN LONG_LONG_MIN
#define stMx(a,b) a = max(a,b)
#define stMn(a,b) a = min(a,b)
typedef pair<int,int> ii;
typedef vector<int> vi;
typedef set<int> si;
typedef vector<ii> vii;
typedef set<ii> sii;
#define REP(i, a, b) for(int i = a; i < b; i++)
#define bit(a,b) (bool)((a)&(1LL<<(30-(b))))
int32_t main(){
    #ifdef ONLINE_JUDGE
        clock_t tStart = clock();
    #else
        ios_base::sync_with_stdio(0); cin.tie(0);
    #endif

    int T; cin >> T; REP(r,0,T) {
        int A, B, K; cin >> A >> B >> K;
        int dp[31][2][2][2];
        REP(i,0,2)REP(j,0,2)REP(k,0,2) dp[0][i][j][k]=i&j&k;
        REP(i,1,31)REP(j,0,2)REP(k,0,2)REP(l,0,2){
            dp[i][j][k][l]=0;
            REP(m,0,2)REP(n,0,2)if((!j||m==bit(A,i))&&(!k||n==bit(B,i))&&(!l||(m&n)==bit(K,i))) REP(o,j,(j||(!m&&bit(A,i)))+1)REP(p,k,(k||(!n&&bit(B,i)))+1)REP(q,l,(l||(!(m&n)&&bit(K,i)))+1) dp[i][j][k][l]+=dp[i-1][o][p][q];
        }
        cout<<"Case #"<<r+1<<": "<<dp[30][0][0][0]<<"\n";
    }

    #ifdef ONLINE_JUDGE
        fprintf(stderr, "\n>> Runtime: %.10fs\n", (double) (clock() - tStart) / CLOCKS_PER_SEC);
    #endif
}