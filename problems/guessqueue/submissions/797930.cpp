#include <bits/stdc++.h>
using namespace std;
signed main()
{
  int n;
  cin >> n;
  pair<int,int> k[n];
  for (int i = 0; i < n; i++) cin >> k[i].first >> k[i].second;
  queue<int> q;
  priority_queue<int> pq;
  multiset<int> s;
  bool que = true;
  bool pri = true;
  bool fic = true;
  for (int i = 0; i < n; i++)
  {
    int type, val;
    type = k[i].first;
    val = k[i].second;
    if (type==1)
    {
      q.push(val);
    }
    else
    {
      int t = q.front();
      q.pop();
      if (t!=val)
      {
        que = false;
        break;
      }
    }
  }
  for (int i = 0; i < n; i++)
  {
    int type,val;
    type = k[i].first;
    val = k[i].second;
    if (type==1)
    {
      pq.push(val);
    }
    else
    {
      int t = pq.top();
      pq.pop();
      if (t!=val) 
      {
        pri = false;
        break;
      }
    }
  }
  int state = 0;
  for (int i = 0; i < n; i++)
  {
    int type, val;
    type = k[i].first;
    val = k[i].second;
    if (type==1)
    {
      s.insert(val);
    }
    else
    {
      if (state==0)
      {
        auto it = prev(s.end());
        if (*it!=val) 
        {
          fic = false;
          break;
        }
        s.erase(it);
      }
      else
      {
        auto it = s.begin();
        if (*it!=val) 
        {
          fic = false;
          break;
        }
        s.erase(it);
      }
      state = 1-state;
    }
  }
  if (que&&!pri&&!fic) cout<<"queue";
  else if (!que&&pri&&!fic) cout<<"priority queue";
  else if (!que&&!pri&&fic) cout<<"fickle minded priority queue";
  else cout<<"unsure";
}