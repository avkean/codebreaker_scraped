#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main()
{
  int a;
  cin >> a;
  int b[a];
  for (int i = 0; i < a; i++) cin >> b[i];
  int vals[a];
  pair<int,int> ranges[a];
  for (int i = 0; i < a; i++) 
  {
    vals[i]=b[i];
    ranges[i]={i,i};
  }
  multiset<pair<int,pair<int,int>>> pq;
  for (int i = 0; i < a; i++) pq.insert({b[i],{i,i}});
  int sum = 0;
  for (int i = 0; i < (a+1)/2; i++)
  {
    auto it = prev(pq.end());
    int val = (*it).first;
    int s = (*it).second.first;
    int e = (*it).second.second;
    int news = s, newe = e;
    pq.erase(it);
    int newsum = -val;
    sum+=val;
    
    if (s==0||e==a-1) newsum-=1e15;
    if (s>0) 
    {
      newsum+=vals[s-1];
      pq.erase(pq.find({vals[s-1],ranges[s-1]}));
      news=ranges[s-1].first;
    }
    if (e<a-1) 
    {
      newsum+=vals[e+1];
      pq.erase(pq.find({vals[e+1],ranges[e+1]}));
      newe=ranges[e+1].second;
    }
    ranges[news]={news,newe};
    ranges[newe]={news,newe};
    vals[news]=newsum;
    vals[newe]=newsum;
    pq.insert({newsum,{news,newe}});
    cout<<sum<<"\n";
  }
}