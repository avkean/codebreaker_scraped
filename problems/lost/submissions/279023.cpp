#include "lost.h"
#include <bits/stdc++.h>
using namespace std;

#define pf printf
#define pb push_back

const int k=16;
int use[(1<<k)+5];
vector<int> AL[(1<<k-1)+5];
map<int,int> m;

void plant_mushrooms(int N){
	for(int i=0;i<(1<<k);++i){
		int a=i>>1,b=i&((1<<k-1)-1);
		if(a!=b){
			AL[a].pb(b);
		}
	}
	int u=0;
	stack<int> s;
	vector<int> v;
	while(true){
		bool go=false;
		for(int v:AL[u]){
			int e=(u<<1)|v;
			if(!use[e]){
				s.push(e);
				u=v;
				use[e]=true;
				go=true;
				break;
			}
		}
		if(go)continue;
		if(s.empty())break;
		int e=s.top();
		s.pop();
		v.pb(e);
		u=e>>1;
	}
	reverse(v.begin(),v.end());
	for(int i=k;i<=N;++i){
		if(v[i-k]%2)plant_mushroom_on(i);
		m[v[i-k]]=i;
	}
}

void play_game(){
	int cur=0,pw=1;
	for(int i=1;i<=k;++i){
		cur+=check_mushroom()*pw;
		pw*=2;
		if(i==k)break;
		if(!walk_left()){
			answer(i);
			return;
		}
	}
	answer(m[cur]);
}

