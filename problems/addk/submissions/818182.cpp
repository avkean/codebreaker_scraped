#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,k;
int a[100005];
int q;
struct node
{
  node *left, *right;
  int S,E,val,inc,dec;
  node (int _s, int _e) : S(_s), E(_e)
  {
    if (S==E)
    {
      val = a[S];
      inc = a[S];
      dec = a[S];
      return;
    }
    int mid = (S+E)/2;
    left = new node(S,mid);
    right = new node(mid+1, E);
    val = left->val + right-> val;
    inc = left->inc + right->inc + right->val * (mid-S+1);
    dec = left->dec + right->dec + left->val * (E-mid);
  }
  void upd(int p, int v)
  {
    if (S==E)
    {
      val = v;
      inc = v;
      dec = v;
      return;
    }
    int mid = (S+E)/2;
    if (p<=mid) left->upd(p,v);
    else right -> upd(p,v);
    val = left->val + right-> val;
    inc = left->inc + right->inc + right->val * (mid-S+1);
    dec = left->dec + right->dec + left->val * (E-mid);
  }
  int qry(int type, int l, int r)
  {
    if (S>=l && E<=r)
    {
      if (type==1) return val;
      if (type==2) return inc;
      if (type==3) return dec;
    }
    int mid = (S+E)/2;
    if (S>r||E<l) return 0;
    if (type==1) return left->qry(1,l,r) + right->qry(1,l,r);
    if (type == 2) return left->qry(2,l,r) + right->qry(2,l,r) + right->qry(1,l,r)*max(0LL,(mid-max(S,l)+1));
    if (type == 3) return left->qry(3,l,r) + right->qry(3,l,r) + left->qry(1,l,r)*max(0LL,(min(E,r)-mid));
  }
} *root;
signed main()
{
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);
  cin >> n >> k;
  for (int i = 1; i <= n; i++) cin >> a[i];
  root = new node(1,n);
  cin >> q;
  for (int i = 0; i < q; i++)
  {
    int type;
    cin >> type;
    if (type==1)
    {
      int d[k];
      for (int j = 0; j < k; j++) cin >> d[j];
      int last = root->qry(1,d[k-1],d[k-1]);
      for (int j = k-2; j >= 0; j--)
      {
        int newindex = d[j];
        int newlast = root->qry(1,d[j],d[j]);
        root->upd(newindex,last);
        last = newlast;
      }
      root->upd(d[k-1],last);
    }
    if (type == 2)
    {
      int l,r,m;
      cin >> l >> r >> m;
      if ((r-l+1)<2*m) m = (r-l+1)-m+1;
      if (m==1||m==(r-l+1)) cout<<root->qry(1,l,r)<<endl;
      else cout<< root->qry(2,l,l+m-2) + m*root->qry(1,l+m-1,r-m+1) + root->qry(3,r-m+2,r) << endl;
    }
  }
}