#include <bits/stdc++.h>
using namespace std;
#define int long long
bool cmp(pair<int,int> a, pair<int,int> b)
{
  if (a.second!=b.second) return a.second>b.second;
  else return a.first>b.first;
}
signed main()
{
  int n,k;
  cin >> n >> k;
  pair<int,int> val[n];
  for (int i = 0; i < n; i++) cin >> val[i].first;
  for (int i = 0; i < n; i++) cin >> val[i].second;
  sort(val,val+n,cmp);
  int suff[n+1];
  fill(suff,suff+n+1,0);
  if (val[n-1].second>val[n-1].first) 
  {
    suff[n-1]=val[n-1].second-val[n-1].first;
  }
  for (int i = n-2; i >= 0; i--)
  {
    if (val[i].second>val[i].first) suff[i]=suff[i+1]+val[i].second-val[i].first;
    else suff[i]=suff[i+1];
  }
  if (k==0)
  {
    cout<<suff[0];
    return 0;
  }
  priority_queue<int> pq;
  int money=0;
  for (int i = 0; i < k; i++)
  {
    money-=val[i].first;
    pq.push(val[i].first);
  }
  int maxx = 0;
  maxx=max(maxx,money+suff[k]);
  for (int i = k; i < n; i++)
  {
    if (!pq.empty())
    {
      money+=pq.top();
      pq.pop();
    }
    money-=val[i].first;
    pq.push(val[i].first);
    money += suff[i+1];
    maxx = max(maxx,money);
    money-=suff[i+1];
  }
  cout<<maxx;
}