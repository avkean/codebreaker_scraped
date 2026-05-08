#include <bits/stdc++.h>
#define pii pair<int,int>
#define ll long long
using namespace std;

const int MAX=1e6+5;

int N;
ll A,B,C;
ll V[MAX];
ll pre[MAX];
ll dp[MAX];

ll cost(int a,int b){
	ll x=pre[b]-pre[a];
	return A*x*x+B*x+C;
}

int turn(int a,int b){ // turning point, leftmost point where val_b >= val_a
	int l=b+1,r=N+1;
	while (l!=r){
		int m=(l+r)/2;
		if (dp[b]+cost(b,m)>=dp[a]+cost(a,m)) r=m;
		else l=m+1;
	}
	return l;
}

deque<int> dq;
ll qry(int x){
	while (dq.size()>=2){
		auto a=dq[0],b=dq[1];
		if (dp[a]+cost(a,x)<=dp[b]+cost(b,x)) dq.pop_front();
		else break;
	}
	auto a=dq.front();
	return dp[a]+cost(a,x);
}

void ins(int x){
	while (dq.size()>=2){
		auto a=dq[dq.size()-1],b=dq[dq.size()-2];
		if (turn(b,a)>=turn(a,x)) dq.pop_back();
		else break;
	}
	dq.push_back(x);
}

int main(){
	cin>>N>>A>>B>>C;
	for (int i=0;i<N;i++) cin>>V[i];
	ll p=0;
	for (int i=0;i<=N;i++) pre[i]=p,p+=V[i];
	ins(0);
	for (int i=1;i<=N;i++){
		dp[i]=qry(i);
		ins(i);
	}
	cout<<dp[N]<<'\n';
}
