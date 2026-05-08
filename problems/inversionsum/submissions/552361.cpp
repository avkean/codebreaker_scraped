#include <bits/stdc++.h>
using namespace std;
#define int long long
#define eb emplace_back
#define pb push_back
#define mp make_pair
typedef pair<int,int> pii;
#define f first
#define s second

bool fbhc_gcj=false;//compile command for fbhc:g++ -Wl,-stack_size,0x10000000 main.cpp -std=c++17

#ifdef local
#define debug(x) cerr<<"Line "<<__LINE__<<": "<<#x<<"="<<x<<'\n';
bool deb=true;
#else
#define debug(x);
bool deb=false;//for in-code checking
#endif

template<class T1, class T2>const auto& min(T1 a, T2 b){return (((a)>(b))?(b):(a));}
template<class T1, class T2>const auto& max(T1 a, T2 b){return (((a)>(b))?(a):(b));}
#define lbd lower_bound
#define upb upper_bound

const int mod=1000000007;
const int half= 500000004;
const int mxn=3e3+5;

int arr[mxn];
int prob[mxn][mxn];

void init(){}

void solve(){
  int n,q;
  cin>>n>>q;
  for(int i=1;i<=n;i++){
    cin>>arr[i];
  }
  for(int i=1;i<=n;i++){
    for(int j=1;j<=n;j++){
      if(arr[i]>arr[j])prob[i][j]=1;
      else prob[i][j]=0;
    }
  }
  int p=1;
  for(int i=0;i<q;i++){
    int a,b;cin>>a>>b;
    for(int j=1;j<=n;j++){
      if(j==a||j==b)continue;
      prob[j][a]=prob[j][b]=(((prob[j][a]+prob[j][b])%mod)*half)%mod;
      prob[a][j]=prob[b][j]=(((prob[a][j]+prob[b][j])%mod)*half)%mod;
    }
    prob[a][b]=prob[b][a]=(((prob[b][a]+prob[a][b])%mod)*half)%mod;
    p=(p<<1)%mod;
  }

  int ans=0;
  for(int i=1;i<=n;i++){
    for(int j=i+1;j<=n;j++){
      ans+=(p*prob[i][j])%mod;
      ans%=mod;
    }
  }
  cout<<ans;
}

int32_t main(){
  ios_base::sync_with_stdio(false);cin.tie(0);
  int tc=1;//cin>>tc;
  init();//pre-comp: set up factorial array etc...
  for(int t=1;t<=tc;t++){
    if(fbhc_gcj)cout<<"Case #"<<t<<": ";
    solve();
  }
  return 0;
}
/*

*/
