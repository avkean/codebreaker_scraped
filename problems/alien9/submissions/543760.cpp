#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <math.h>
#include <set>
#include <string>
#include <queue>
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

/*LL check(LL n){
  LL f[n+2];
  f[1]=0;
  LL cnt=1;
  FR(i,2,n+1){
    if (i*(i+1)%4==0) f[i]=f[i/2]+1;
    else f[i]=f[i/2]-1;
    if (f[i]==0) cnt++;
  }
  return cnt;
}*/

string bin(LL n){
  if (n==1) return "1";
  if (n==0) return "0";
  string ans;
  if (n%2==1) ans=bin(n/2)+"1";
  else ans=bin(n/2)+"0";
  return ans;
}
LL dp1[69][267]; LL dp0[69][267];
signed main(){
  FOR(i,69) FOR(j,267){
    dp0[i][j]=0;
    dp1[i][j]=0;
  }
  dp0[1][0+69]=1;
  dp0[2][-1+69]=1;
  dp0[2][1+69]=1;
  //praying to the dp gods rn
  dp1[1][0+69]=1;
  dp1[2][-1+69]=1;
  dp1[2][1+69]=1;
  FR(i,2,68) FOR(j,267){
    dp0[i+1][j]=dp1[i][j+1]+dp0[i][j-1];
    dp1[i+1][j]=dp0[i][j+1]+dp1[i][j-1];
  }
  
  LL n; cin>>n;
  string s=bin(n);
  LL size=SZ(s); 
  
  LL ans[size+1]; LL d[size];
  d[0]=0;
  FR(i,1,size){
    if (s[i]==s[i-1]) d[i]=d[i-1]+1;
    else d[i]=d[i-1]-1;
  }
  int yes;
  if (d[size-1]==0) yes=1;
  else yes=0;
  FR(i,1,size){
    if (s[i]==s[i-1]) d[i]-=2;
    else d[i]+=2;
  }
  
  FOR(i,size+1) ans[i]=0;
  FOR(i,size) ans[0]+=dp1[i][69];
  FR(i,1,size){
    if (s[i]=='0') continue;
    ans[i]=dp0[size-i-1][-d[i]-1+69]+dp1[size-i-1][-d[i]+1+69];
  }
  ans[size]=yes;

  LL total=0;
  FOR(i,size+1) total+=ans[i];
  cout<<total;
  return 0;
}