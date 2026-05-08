#include "superfanclub.h"
#include <bits/stdc++.h>
using namespace std;
#define f first
#define s second
typedef long long ll;

vector<vector<pair<ll, int>>> ch;
vector<long long> dep, s;
void init(int N, int S[]) {
	/*cout<<N<<endl;
	for(int i=0;i<(1<<N);i++){
		cout<<S[i]<<" ";
	}
	cout<<endl;*/
	ch.resize(1<<N);
	dep.resize(1<<N, 0);
	s.resize(1<<N, 0);
	for(int i=0;i<(1<<N);i++)s[i]=S[i];
	int p;
    auto dfs=[&](auto && dfs, int x, ll d)->void{
		//cout<<"at "<<x<<" p is "<<p<<" dist is " << d<<endl;
		ch[p].push_back({d, x});
		for(int i=0;i<=1;i++){
			int to=x*2+i;
			if(to >= (1<<N))continue;
			dep[to]=dep[x] + s[to];
			dfs(dfs, to, d+s[to]);
		}
	};
	for(int i=1;i<(1<<N);i++){
		p=i;
		dfs(dfs, i, 0);
		sort(ch[i].begin(),ch[i].end());
	}
	/*for(int i=1;i<(1<<N);i++){
		cout<<i<<" "<<dep[i]<<endl;
	}*/
	/*for(int i=1;i<(1<<N);i++){
		for(auto [a, b] : ch[i]){
			cout<<a<<" "<<b<<" ";
		}
		cout<<endl;
	}*/
}

int find_closest(int F, long long D) {
	pair<long long, int> ans={1e15, 0};
	int c=F;
    auto it = lower_bound(ch[c].begin(), ch[c].end(), make_pair(D, -1));
	if(it != ch[c].end()){
		ans=min(ans, make_pair(abs((*it).f - D), (*it).s));
	}
	if(it != ch[c].begin()){
		it=prev(it);
		it=lower_bound(ch[c].begin(),ch[c].end(), make_pair((*it).f, -1));
		ans=min(ans, make_pair(abs((*it).f - D), (*it).s));
	}
	int prv=c;
	c/=2;
	while(c>=1){
		ans=min(ans, make_pair(abs(dep[F] - dep[c] - D), c));
		
		int oc=(c*2==prv?c*2+1:c*2);
		ll alr=abs(dep[c] - dep[F]) + s[oc];
		//cout<<"dep[c] is " << dep[c] << " dep[f] is " << dep[F]<<" c is " << c << " oc is " << oc << " alr " <<alr<<endl;
		auto it=lower_bound(ch[oc].begin(),ch[oc].end(),make_pair(D-alr, -1));
		if(it != ch[oc].end()){
			ans=min(ans, make_pair(abs((*it).f + alr - D), (*it).s));
		}
		if(it != ch[oc].begin()){
			it=prev(it);
			it=lower_bound(ch[oc].begin(),ch[oc].end(), make_pair((*it).f, -1));
			ans=min(ans, make_pair(abs((*it).f + alr - D), (*it).s));
		}
		prv=c;
		c/=2;
	}
    return ans.s;
}
