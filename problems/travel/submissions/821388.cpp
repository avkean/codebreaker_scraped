#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
  int n;
  cin >> n;
  int h[n+1];
  int minn = LLONG_MAX, maxx = LLONG_MIN;
  for (int i = 0; i <= n; i++)
  {
    cin >> h[i];
    minn=min(minn,h[i]);
    maxx=max(maxx,h[i]);
  }
  cout<<maxx-minn<<" ";
  sort(h+1,h+n+1);
  deque<int> prev;
  deque<int> tebron;
  for (int i = 1; i <= n; i++)
  {
    prev.push_back(h[i]);
    tebron.push_back(h[i]);
  }
  int opt1[n+1];
  int opt2[n+1];
  opt1[0]=h[0];
  opt2[0]=h[0];
  for (int i = 1; i <= n; i++)
  {
    if (i%2==1)
    {
      opt1[i]=prev.front();
      prev.pop_front();
      opt2[i]=tebron.back();
      tebron.pop_back();
    }
    else
    {
      opt1[i]=prev.back();
      prev.pop_back();
      opt2[i]=tebron.front();
      tebron.pop_front();
    }
  }
  int sum1 = 0, sum2 = 0;
  for (int i = 1; i <= n; i++)
  {
    sum1 += max(abs(opt1[i]-opt1[i-1]),abs(h[0]-opt1[i]));
    sum2 += max(abs(opt2[i]-opt2[i-1]), abs(h[0]-opt2[i]));
  }
  cout<<max(sum1,sum2);
}