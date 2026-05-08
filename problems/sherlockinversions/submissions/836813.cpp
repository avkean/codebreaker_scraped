#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
using namespace std;

const int MAX=1e5+5;
const int BKT=350;

struct FT{
   int A[2*MAX];
   void upd(int x,int a){
       x++;
       while (x>0&&x<2*MAX) A[x]+=a,x+=x&-x;
   }
   int qry(int x){
       x++;
       int ans=0;
       while (x>0&&x<2*MAX) ans+=A[x],x-=x&-x;
       return ans;
   }
   int qry(int x,int y){ return qry(y)-qry(x-1); }
} *ft=new FT();

bool cmp(pair<pii,int> a,pair<pii,int> b){ return a.first.second<b.first.second; }

int N,Q;
int A[MAX];
vector<int> desc;
vector<pair<pii,int>> qs[BKT]; // {l,r} by l bucket, increasing r

ll ans[MAX];

ll c=0;
void insl(int x){
	c+=ft->qry(0,A[x]-1);
	ft->upd(A[x],1);
}
void reml(int x){
	c-=ft->qry(0,A[x]-1);
	ft->upd(A[x],-1);
}
void insr(int x){
	c+=ft->qry(A[x]+1,N-1);
	ft->upd(A[x],1);
}
void remr(int x){
	c-=ft->qry(A[x]+1,N-1);
	ft->upd(A[x],-1);
}

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>N>>Q;
	for (int i=0;i<N;i++) cin>>A[i],desc.push_back(A[i]);
	sort(desc.begin(),desc.end());
	for (int i=0;i<N;i++) A[i]=lower_bound(desc.begin(),desc.end(),A[i])-desc.begin();
	for (int i=0;i<Q;i++){
		int x,y;cin>>x>>y;x--,y--;
		qs[x/BKT].push_back({{x,y},i});
	}
	for (int i=0;i<BKT;i++) sort(qs[i].begin(),qs[i].end(),cmp);
	int l=0,r=-1;
	for (int i=0;i<BKT;i++){
		for (auto [pr,qi]:qs[i]){
			auto [x,y]=pr;
			while (x<l) insl(--l);
			while (x>l) reml(l++);
			while (y<r) remr(r--);
			while (y>r) insr(++r);
			ans[qi]=c;
		}
	}
	for (int i=0;i<Q;i++) cout<<ans[i]<<'\n';
}
