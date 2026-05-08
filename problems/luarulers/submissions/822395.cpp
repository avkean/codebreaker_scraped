#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
  int n,m;
  cin >> n >> m;
  int a[n],b[m+1];
  int pref[n];
  cin >> a[0];
  pref[0]=a[0];
  for (int i = 1; i < n; i++) 
  {
    cin >> a[i];
    pref[i]=pref[i-1]+a[i];
  }
  for (int i = 0; i < m; i++) 
  {
    cin >> b[i];
    b[i]--;
  }
  sort(b,b+m);
  b[m]=LLONG_MAX;
  int last = 0;
  int cnt = 0;
  for (int i = 0; i < b[0]; i++)
  {
    if (pref[i]==0) cnt++;
  }
  map<int,int> mm;
  int ptr = 1;
  for (int i = b[0]; i < n; i++)
  {
    if (i == b[ptr])
    {
      int tebron = -1;
      for (auto it = mm.begin(); it != mm.end(); it++) tebron = max(tebron,it->second);
      cnt+=max(tebron,0LL);
      mm.clear();
      ptr++;
      mm[pref[i]]++;
    }
    else
    {
      mm[pref[i]]++;
    }
  }
  int tebron = -1;
  for (auto it = mm.begin(); it != mm.end(); it++) tebron = max(tebron,it->second);
  cnt+=max(tebron,0LL);
  cout<<cnt;
}