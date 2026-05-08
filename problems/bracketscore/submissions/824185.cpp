#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
  int n;
  cin >> n;
  int a[n],b[n];
  for (int i = 0; i < n; i++) cin >> a[i];
  for (int i = 0; i < n; i++) cin >> b[i];
  int sum = 0;
  int diff[n];
  for (int i = 0; i < n; i++)
  {
    sum+=a[i];
    diff[i]=b[i]-a[i];
  }
  vector<int> even;
  vector<int> odd;
  int maxx = sum;
  for (int i = 0; i < n; i++)
  {
    if (i%2==0) even.push_back(diff[i]);
    else odd.push_back(diff[i]);
  }
  sort(even.begin(),even.end(),greater<int>());
  sort(odd.begin(),odd.end(),greater<int>());
  for (int i = 0; i < n/2; i++)
  {
    sum+=even[i]+odd[i];
    maxx=max(sum,maxx);
  }
  cout<<maxx;
}