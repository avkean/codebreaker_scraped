#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
using namespace std;

const int MAX=2e6+5;
const int INF=1<<30;
const int MID=1e6;

int N,Q;

vector<int> A0[MAX],A1[MAX];
pair<ll,ll> ans0[MAX],ans1[MAX];

ll gcd(ll a,ll b){
	while (b!=0) a%=b,swap(a,b);
	return a;
}

void solve(vector<int> A[],pair<ll,ll> ans[]){
	int prv=-1,cur=1e6;
	int p=0;
	// {l,d}
	vector<pair<ll,ll>> stk;
	while (true){
		for (int i=prv+1;i<=cur;i++){
			for (auto r:A[i]){
				if (r<=cur) continue;
				ll l0=i,d0=r-l0;
				while (stk.size()){
					auto [l1,d1]=stk.back();
					if (l1+d1<=l0+d0) stk.pop_back();
					else break;
				}
				while (stk.size()>=2){
					auto [l1,d1]=stk.back();
					auto [l2,d2]=*----stk.end();
					if (abs(d2*l1-d1*l2)*abs(d2-d0)<=abs(d2*l0-d0*l2)*abs(d2-d1)) stk.pop_back();
					else break;
				}
				stk.push_back({l0,d0});
			}
		}
		if (!stk.size()) break;
		int nxt=stk[0].first+stk[0].second;
		for (int i=cur+1;i<=nxt;i++){
			while (stk.size()>=2){
				auto [l1,d1]=stk.back();
				auto [l2,d2]=*----stk.end();
				if ((i-l1)*(d2)>=(i-l2)*(d1)) stk.pop_back();
				else break;
			}
			auto [l,d]=stk.back();
			auto a=d*p+i-l;
			auto b=d;
			auto g=gcd(a,b);
			ans[i]={a/g,b/g};
		}
		stk.clear();
		prv=cur,cur=nxt;
		p++;
	}
}

int main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>N>>Q;
	for (int i=0;i<N;i++){
		int a,b;cin>>a>>b;
		if (a<b) A0[a+MID].push_back(b+MID);
		else A1[-a+MID].push_back(-b+MID);
	}
	solve(A0,ans0);
	solve(A1,ans1);
	while (Q--){
		int x;cin>>x;
		pair<ll,ll> ans;
		if (x>0) ans=ans0[x+MID];
		else ans=ans1[-x+MID];
		cout<<ans.first<<' '<<ans.second<<'\n';
	}
}
