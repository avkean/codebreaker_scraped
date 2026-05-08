#include <bits/stdc++.h>
#define Nmax 200009
#define ed "\n"
#define int long long 
#define INF 1000000000009
#define fast() ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
using namespace std;
int n,k;
string b;
string s[Nmax];
int prefix[109][Nmax];
int cnp(int l, int r, int j, int target)
{
  int kk=-1;
  while(l<=r)
  {
    int m=l+(r-l)/2;
    if(prefix[j][m]>target)
    {
      kk=m;
      r=m-1;
    }
    else l=m+1;
  }
  return kk;
}
signed main()
{
  fast()
  cin>>n>>k;
  cin>>b;
  b=" "+b;
  int bz=(int)b.size();
  for(int i=1;i<=n;i++)
  {
    cin>>s[i];
    s[i]=" "+s[i];
  }
  for(int i=1;i<=n;i++)
  {
    int sz=(int)s[i].size();
    for(int j=1;j<sz;j++)
    {
      if(i==1)prefix[j][i-1]=0;
      prefix[j][i]=prefix[j][i-1];
      if(s[i][j]=='1')prefix[j][i]++;
    }
  }
 int ans=0;
  for(int i=1;i<=n;i++)//start 
  {
    int sz=(int)s[i].size();
    int mi=n+1,ma=0;
//if(i==n)continue;
    for(int j=1;j<sz;j++)
    {
      int vt=cnp(i,n,j,prefix[j][i-1]); //cout<<prefix[j][i-1]+1<<" ";
    //  cout<<vt<<" ";
      if(b[j]=='1')
      {
        if(vt==-1)
        {
          ma=n+1;
          //co=1;
         // break;
        }
        else ma=max(ma,vt);
      }
      else
      {
        if(vt!=-1)mi=min(mi,vt);
      }
     // cout<<vt<<" ";
    }
  //cout<<ma<<" "<<mi;
 // cout<<ed;
   if(mi > ma)
{
    if(ma == 0) ans += mi - i;
    else ans += mi - ma;
}
  }
  cout<<ans;
    return 0;
}
/*
4 4
1011

1000
0011
0101
1011


*/



