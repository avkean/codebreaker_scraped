#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
#define mp make_pair
#define pb push_back
#define LL_MAX LONG_LONG_MAX
#define LL_MIN LONG_LONG_MIN
#define speed ios_base::sync_with_stdio(false); cin.tie(0)
#define stMx(a,b) a = max(a,b)
#define stMn(a,b) a = min(a,b)
typedef pair<int,int> ii;
typedef vector<int> vi;
typedef set<int> si;
typedef vector<ii> vii;
typedef set<ii> sii;
#define REP(i, a, b) for(int i = a; i < b; i++)
#define HASTC 0
void solvetc(int idx) {
    int N, cnt=0; string T; cin >> N >> T;
    string S; cin >> S; REP(i,0,N) cnt+=(S[i]&1);
    if((cnt&1)!=(T[T.size()-1]&1)||(T.size()<=9&&cnt>stoll(T))) cout<<0;
    else if(T=="0"||T=="1"||(T.size()<=9&&cnt==stoll(T))) cout<<1;
	else if(cnt>=2) cout<<0;
    else cout<<(N&1);
}
int32_t main() {
    int tc;
    if(HASTC) cin>>tc;
    else tc=1;
    for(int i=0;i<tc;i++) solvetc(i);    
}