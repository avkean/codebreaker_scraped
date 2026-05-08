#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
int n;
vector<int> adj[100005];
bool can=true;
int check(int x, int p, int l){
	vector<int> kids;
	for(int i:adj[x]){
		if(i==p) continue;
		int hm=check(i,x,l)+1;
		if(!can) return -1;
		if(hm<l) kids.push_back(hm);
	}
	sort(kids.begin(),kids.end());
	int cnt=kids.size()-1;
	vector<int> cannot;
	for(int i=0; i<(int)kids.size(); i++){
		if(cnt<i) break;
		while(cnt>i&&kids[i]+kids[cnt]>l){
			cannot.push_back(cnt);
			cnt--;
		}
		if(cnt<=i||kids[i]+kids[cnt]!=l) cannot.push_back(i);
		else cnt--;
	}
	if(cannot.size()>1) can=false;
	if(!cannot.empty()) return kids[cannot[0]];
	else return 0;
}
int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin >> n;
	for(int i=0; i<n-1; i++){
		int a,b;
		cin >> a >> b;
		adj[a].push_back(b);
		adj[b].push_back(a);
	}
	for(int i=1; i<n; i++){
		if((n-1)%i==0){
			can=true;
			int lol=check(1,-1,i);
			if(can&&lol==0) cout << 1;
			else cout << 0;
		}
		else cout << 0;
	}
}
