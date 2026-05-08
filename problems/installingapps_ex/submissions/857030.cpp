#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
#define PQ priority_queue
using namespace std;

const int MAX=200005;
const int INF=1<<30;

struct AP{
	int d,s,i;
};

int N,K;
AP A[MAX];
PQ<pii> pq;
bool ans[MAX];
vector<int> out;

int main(){
	cin>>N>>K;
	for (int i=0;i<N;i++) cin>>A[i].d>>A[i].s,A[i].i=i;
	for (int i=0;i<N;i++) A[i].d=max(A[i].s,A[i].d);
	sort(A,A+N,[](AP& a,AP& b){return a.d-a.s>b.d-b.s;});
	int l=0,r=N;
	while (l!=r){
		while (pq.size()) pq.pop();
		int m=(l+r)>>1;
		int x=m+1;
		int S=K;
		for (int i=0;i<N;i++){
			if (pq.size()<x&&S>=A[i].d){
				pq.push({A[i].s,i});
				S-=A[i].s;
			}else if (pq.size()){
				auto [w,y]=pq.top();
				if (A[i].s<w&&S+w>=A[i].d){
					pq.pop();
					pq.push({A[i].s,i});
					S+=w-A[i].s;
				}
			}
		}
		if (pq.size()==x) l=m+1;
		else r=m;
	}
	while (pq.size()) pq.pop();
	int x=l;
	int S=K;
	for (int i=0;i<N;i++){
		if (pq.size()<x&&S>=A[i].d){
			pq.push({A[i].s,i});
			S-=A[i].s;
			ans[i]=1;
		}else if (pq.size()){
			auto [w,y]=pq.top();
			if (A[i].s<w&&S+w>=A[i].d){
				pq.pop();
				pq.push({A[i].s,i});
				ans[y]=0;
				ans[i]=1;
				S+=w-A[i].s;
			}
		}
	}
	for (int i=0;i<N;i++) if (ans[i]) out.push_back(A[i].i);
	cout<<x<<'\n';
	for (auto x:out) cout<<x+1<<' ';cout<<'\n';
}

