#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
  int a;
  cin >> a;
  int b[a];
  for (int i = 0; i < a; i++) cin >> b[i];
  int l[a],r[a];
  fill(l,l+a,0);
  fill(r,r+a,0);
  stack<pair<int,int>> ll;
  int sum = 0;
  for (int i = 0; i < a; i++)
  {
    int cur = b[i];
    int cnt = 1;
    while (!ll.empty() && ll.top().first>cur)
    {
      sum-=ll.top().first*ll.top().second;
      cnt+=ll.top().second;
      ll.pop();
    }
    sum+=cur*cnt;
    ll.push({cur,cnt});
    l[i]=sum;
  }
  sum = 0;
  stack<pair<int,int>> rr;
  for (int i = a-1; i >= 0; i--)
  {
    int cur = b[i];
    int cnt = 1;
    while (!rr.empty() && rr.top().first>cur)
    {
      sum-=rr.top().first*rr.top().second;
      cnt+=rr.top().second;
      rr.pop();
    }
    sum+=cur*cnt;
    rr.push({cur,cnt});
    r[i]=sum;
  }
  int maxx = LLONG_MIN;
  for (int i = 0; i < a; i++)
  {
    int curr = l[i]+r[i]-b[i];
    maxx=max(maxx,curr);
  }
  cout<<maxx;
}