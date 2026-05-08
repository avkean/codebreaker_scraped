#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define f first
#define s second
#define pb push_back
#define eb emplace_back
#define _ mxn

struct node{//range sum...
  int s,e,v,lz=0;
  node *l,*r;
  node(int ss,int ee){
    s=ss;e=ee;
    v=0;
    l=r=NULL;
  }
  void prop(){
    if(s<e){
      if(!l)l=new node(s,(s+e)/2);
      if(!r)r=new node((s+e)/2+1,e);
      l->add(s,e,lz);
      r->add(s,e,lz);
      lz=0;
    }
  }
  void add(int a,int b,int c){
    if(a<=s && e<=b){
      lz+=c;
      v+=(e-s+1)*c;
      return;
    }
    prop();
    if(a<=(s+e)/2)l->add(a,b,c);
    if((s+e)/2<b)r->add(a,b,c);
    v=l->v+r->v;
  }
  int query(int a,int b){
    if(a<=s && e<=b)return v;
    prop();
    int ans=0;
    if(a<=(s+e)/2)ans=l->query(a,b);
    if((s+e)/2<b)ans+=r->query(a,b);
    return ans;
  }
} *root;

int n, q, in, x, v;
signed main(){
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>n>>q;
	root = new node(0, n);
	while(q--){
		cin>>in;
		if(in==1){
			cin>>x>>v;
			int pv=root->query(x, x);
			root->add(x, x, v-pv);
		}
		else{
			cin>>x;
			cout<<root->query(x, x)<<'\n';
		}
	}
}