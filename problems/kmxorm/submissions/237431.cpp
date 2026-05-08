#include <bits/stdc++.h>
using namespace std;
 
typedef long long ll;
#define int ll
typedef pair<int, int> pi;
typedef vector <int> vi;
typedef vector <pi> vpi;
typedef pair <pi,pi> pipi;
typedef pair<pi, ll> pii;
typedef set <ll> si;
typedef long double ld;
#define f first
#define s second
#define mp make_pair
#define FOR(i,s,e) for(int i=s;i<=int(e);++i)
#define DEC(i,s,e) for(int i=s;i>=int(e);--i)
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define lbd(x, y) lower_bound(all(x), y)
#define ubd(x, y) upper_bound(all(x), y)
#define aFOR(i,x) for (auto i: x)
#define mem(x,i) memset(x,i,sizeof x)
#define fast ios_base::sync_with_stdio(false),cin.tie(0),cout.tie(0)
#define maxn 1000010
#define INF (ll)1e18
#define MOD 1000000007
typedef pair <vi, int> pvi;
typedef pair <int,pi> ipi;
typedef vector <pii> vpii;
#define DEBUG 0

int N,M;
const int inv2 = 500000004;
unordered_map <int, unordered_map <int,int> > S[61];

int Sf(int N,int Mshift,int P,int Q){
    if (N == 0) return (Q & (M >> Mshift));
    if ((M >> Mshift) == 0) return 0;
    if (__builtin_clzll(M>>Mshift) > 0){
        P &= (1LL << (63 - __builtin_clzll(M>>Mshift)+1)) - 1;
        Q &= (1LL << (63 - __builtin_clzll(M>>Mshift)+1)) - 1;
    }           
    assert(Q <= 2*(M>>Mshift));
    if (S[Mshift][N].find(Q) != S[Mshift][N].end()) return S[Mshift][N][Q]; 

    //cout << N << ' ' << (M >> Mshift) << ' ' << P << ' ' << Q << '\n';
    
    S[Mshift][N][Q] = 0;

    FOR(kr,0,1){
        int Cr = (kr * P + Q) & 1;
        (S[Mshift][N][Q] += (2*Sf((N-kr)/2,Mshift+1,P,(kr*P+Q)/2))%MOD) %= MOD;
        (S[Mshift][N][Q] +=  ((N-kr)/2 + 1) * (Cr & (M >> Mshift))) %= MOD;
   }
    return S[Mshift][N][Q];
}


int32_t main(){
    cin >> N >> M;

    //cout << 63 - __builtin_
    //cout << "AAA " << Sf(1,1,6,3) << '\n';
    int ans = (((((((M%MOD)*(N%MOD))%MOD)*((N%MOD)+1)) % MOD) * inv2) % MOD + ((N%MOD)*(M%MOD))%MOD) % MOD;
    ans -= (2 * Sf(N,0,M,0)) % MOD;
    cout << (ans%MOD + MOD) % MOD;
}