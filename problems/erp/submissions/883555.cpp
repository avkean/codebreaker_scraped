#include <bits/stdc++.h>
using namespace std;
#define int long long 

const long long INF = 1e18;
vector<vector<pair<int,int>>> adjlist;
vector<int> start;
vector<int> sends;
int x,y;

void dijkstrastart(){
	priority_queue<pair<int,int> , vector<pair<int,int>> ,greater<pair<int,int>>> pv;
	pv.push({0,0});
	start[0]=0;
	while (!pv.empty()){
		auto [d,u] = pv.top();
		pv.pop();
		if (d > start[u]) continue;
		
		for (auto& link:adjlist[u]){
			auto [l,r] = link;
			//cout<<l<<" "<<r<<endl;
			if (d + l >= start[r]) continue;
			start[r] = d + l;
			pv.push({start[r],r});
			
		}
		
	}
	
}

void dijkstraend(){
	priority_queue<pair<int,int> , vector<pair<int,int>> ,greater<pair<int,int>>> pv;
	pv.push({0,x-1});
	sends[x-1]=0;
	while (!pv.empty()){
		auto [d,u] = pv.top();
		pv.pop();
		if (d > sends[u]) continue;
		
		for (auto& link:adjlist[u]){
			auto [l,r] = link;
			//cout<<l<<" "<<r<<endl;
			if (d + l >= sends[r]) continue;
			sends[r] = d + l;
			pv.push({sends[r],r});
			
		}
		
	}
	
	
}
int lookup(int m, int n){
	int val=-min(start[m]+sends[n],start[n]+sends[m])+start[x-1];
	//cout<<val<<endl;
	if (val<=0){
	return -1;
	}else{
	return val-1;
	}
}

int32_t main(){
cin>>x>>y;
adjlist.resize(x);
start.resize(x,INF);
sends.resize(x,INF);
for(int i=0; i<y; i++){
	int a,b,c;
	cin>>a>>b>>c;
	adjlist[a].push_back({c,b});
	adjlist[b].push_back({c,a});
	
}

dijkstrastart();
dijkstraend();
int k;
cin>>k;
while(k--){
	int rx,ry;
	cin>>rx>>ry;
	cout<<lookup(rx,ry)<<endl;
}

}