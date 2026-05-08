#include <bits/stdc++.h>
#define Nmax 1000009
#define ed "\n"
#define int long long 
#define INF 1000000000009
#define fast() ios_base::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
using namespace std;
int n,m;
int a[Nmax];
int check(int M)
{
  int sum=0;
  for(int i=1;i<=m;i++)
  {
    sum+=a[i]/M;
    if(a[i]%M!=0)sum++;
  }
  return sum;
}
signed main()
{
  fast();
  cin>>n;
  for(int i=1;i<=n;i++)
  {
    cin>>a[i];
  }
  int ma=INF,pos=1;
  for(int i=1;i<=n;i++)
  {
    if(a[i]<ma)
    {
      pos=i;
      ma=a[i];
    }
  }
  int ans1=ma*n;
  for(int i=1;i<=n;i++)
  {
    a[i]-=ma;
  }
  sort(a+1,a+1+n,greater<int>());
  int sum=0;
  for(int i=1;i<=n;i++)
  {
    if(a[i]>0)sum++;
    else
    {
      break;
    }
  }
  cout<<ans1+sum;
    return 0;
}