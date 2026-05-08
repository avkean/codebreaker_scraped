#include <bits/stdc++.h>
using namespace std;
deque<pair<long long,long long> > dq;
long long f(pair<long long,long long> l, long long x){
	return l.first*x+l.second;
}
long double inter(pair<long long,long long> a, pair<long long,long long> b){
	return (long double)(b.second-a.second)/(a.first-b.first);
}
void ins(pair<long long,long long> l){
	while(dq.size()>1&&inter(l,dq[dq.size()-2])<=inter(dq[dq.size()-1],dq[dq.size()-2])){
		dq.pop_back();
	}
	dq.push_back(l);
}
long long query(long long x){
	while(dq.size()>1&&f(dq[0],x)>f(dq[1],x)){
		dq.pop_front();
	}
	return f(dq[0],x);
}
int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    long long w[n+1],d[n+1];
    for(int i=0; i<n; i++) cin >> w[i] >> d[i];
    w[n]=0; d[n]=0;
    for(int i=n-1; i>=0; i--) d[i]+=d[i+1];
    long long prefw[n+1],prefc[n+1];
    prefw[n]=prefc[n]=0;
    for(int i=n-1; i>=0; i--){
		prefw[i]=prefw[i+1]+w[i];
		prefc[i]=prefc[i+1]+w[i]*d[i];
	}
	ins({0,0});
	long long ans=prefc[0];
	for(int i=n-1; i>=0; i--){
		long long cur=prefc[0]-d[i]*(prefw[0]-prefw[i+1])+query(prefw[i+1]);
		ans=min(ans,cur);
		if(d[i]!=d[i+1]) ins({-d[i],prefw[i+1]*d[i]});
	}
	cout << ans;
}