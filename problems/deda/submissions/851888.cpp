#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
#define int long long
int INF = 1e18;
struct node 
{
  node *left, *right;
  int S,E,val;
  node (int _s, int _e) : S(_s), E(_e)
  {
    if (S==E)
    {
      val = INF;
      return;
    }
    int mid = (S+E)/2;
    left = new node(S,mid);
    right = new node(mid+1,E);
    val = min(left->val, right->val);
  }
  int qry(int b, int y)
  {
    int mid = (S+E)/2;
    if (val > y) return INF;
    if (S==E) return S;
    if (b>mid) return right->qry(b,y);
    if (left->val <= y)
    {
      int ans = left->qry(b,y);
      if (ans != INF) return ans;
    }
    return right->qry(b,y);
  }
  void upd(int x,int a)
  {
    if (S==E) 
    {
      val = x;
      return;
    }
    int mid = (S+E)/2;
    if (a<=mid) left->upd(x,a);
    else right->upd(x,a);
    val = min(left->val, right->val);
  }
} *root;
signed main()
{
  int n,q;
  cin >> n >> q;
  root = new node(1,n);
  for (int i = 0; i < q; i++)
  {
    char type;
    cin >> type;
    if (type=='M')
    {
      int x,a;
      cin >> x >> a;
      root->upd(x,a);
    }
    else
    {
      int y,b;
      cin >> y >> b;
      int ans = root->qry(b,y);
      if (ans==INF) cout<<-1<<"\n";
      else cout<<ans<<"\n";
    }
  }
}