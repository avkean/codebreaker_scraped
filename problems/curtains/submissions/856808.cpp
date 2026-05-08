#include <bits/stdc++.h>
#define pii pair<int,int>
#define ll long long
using namespace std;

const int MAX=5e5+5;
const int INF=1<<30;

int N,M,Q;

vector<int> S[MAX];
vector<int> E[MAX];

struct SRQ{
	int s,e,m,d;
	SRQ *l,*r;
	vector<int> vctl,vctr;
	SRQ(int s,int e):s(s),e(e),m((s+e)/2),d(e-s+1){
		if (d==0) return;
		
		vector<int> stk;
		for (int x=m;x>=s;x--){
			int v=INF;
			for (auto a:S[x]){
				if (a>e) continue;
				if (a>=m){
					v=min(v,a);
				}
				else while (stk.size()&&stk.back()<=a+1) v=min(v,vctl[m-stk.back()]),stk.pop_back();
			}
			stk.push_back(x);
			vctl.push_back(v);
		}
		stk.clear();
		for (int x=m;x<=e;x++){
			int v=-INF;
			for (auto a:E[x]){
				if (a<s) continue;
				if (a<=m){
					v=max(v,a);
				}
				else while (stk.size()&&stk.back()>=a-1) v=max(v,vctr[stk.back()-m]),stk.pop_back();
			}
			stk.push_back(x);
			vctr.push_back(v);
		}
		
		if (d==1) return;
		l=new SRQ(s,m-1);
		r=new SRQ(m+1,e);
	}
	bool qry(int x,int y){
		if (y<m) return l->qry(x,y);
		if (x>m) return r->qry(x,y);
		return x<=vctr[y-m]&&y>=vctl[m-x];
	}
};

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>N>>M>>Q;
	for (int i=0;i<M;i++){
		int x,y;cin>>x>>y;x--,y--;
		S[x].push_back(y);
		E[y].push_back(x);
	}
	auto srq=new SRQ(0,N-1);
	while (Q--){
		int x,y;cin>>x>>y;x--,y--;
		cout<<(srq->qry(x,y)?"YES":"NO")<<'\n';
	}
}
