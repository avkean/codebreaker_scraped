#include <bits/stdc++.h>
using namespace std;

#define fi first
#define se second
#define mp make_pair
#define pb emplace_back
#define ALL(x) x.begin(),x.end()
#define SZ(x) (int)x.size()
typedef long long ll;
typedef pair<int,int> ii;
typedef pair<ii,ii> i4;
const int MOD=1000000007;
const int INF=1012345678;
const ll LLINF=1012345678012345678LL;
const double PI=3.1415926536;
const double EPS=1e-14;

int n,q;
int arr[200005];
ll d[200005];

struct node{
	int s,e,m;
	ll v[2][2];
	node *l,*r;
	node(int S,int E){
		s=S;e=E;m=(s+e)/2;
		if(s==e){
			v[1][1]=abs(d[s]);
			v[0][0]=v[0][1]=v[1][0]=0;
		}else{
			l=new node(s,m);
			r=new node(m+1,e);
			merge();
		}
	}
	void merge(){
		bool b1=(d[m]>0),b2=(d[m+1]>0);
		if(b1!=b2){
			for(int i=0;i<2;i++){
				for(int j=0;j<2;j++){
					v[i][j]=max(l->v[i][0]+r->v[1][j],l->v[i][1]+r->v[0][j]);
				}
			}
		}else{
			for(int i=0;i<2;i++){
				for(int j=0;j<2;j++){
					v[i][j]=l->v[i][1]+r->v[1][j];
				}
			}
		}
	}
	void upd(int x){
		if(s==e){
			v[1][1]=abs(d[s]);
			return;
		}
		if(x<=m)l->upd(x);
		else r->upd(x);
		merge();
	}
	ll qry(){
		return v[1][1];
	}
}*root;

int main(){
	scanf("%d%d",&n,&q);
	for(int i=0;i<n;i++){
		scanf("%d",&arr[i]);
		if(i)d[i]=arr[i]-arr[i-1];
	}
	root=new node(1,n-1);
	int a,b,x;
	for(int i=0;i<q;i++){
		scanf("%d%d%d",&a,&b,&x);a--;b--;
		d[a]+=x;d[b+1]-=x;
		if(a>0)root->upd(a);
		if(b<n)root->upd(b+1);
		printf("%lld\n",root->qry());
	}
}
