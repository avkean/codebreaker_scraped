#include <bits/stdc++.h>
using namespace std;
long long minimum_walk(vector<int> p, int s){
	long long ans=0;
	int n=p.size(),v[n],grp[n];
	memset(v,0,sizeof(v));
	vector<pair<int,int> > rans;
	for(int i=0; i<n; i++){
		if(v[i]){
			continue;
		}
		int c=i,g=rans.size();
		pair<int,int> yey={i,i};
		while(!v[c]){
			grp[c]=g;
			yey.second=max(yey.second,c);
			v[c]=1;
			ans+=abs(p[c]-c);
			c=p[c];
		}
		rans.push_back(yey);
	}
	while(!rans.empty()&&rans.back().first==rans.back().second){
		if(rans.back().first==s) break;
		rans.pop_back();
	}
	int cnt=0;
	while(cnt<(int)rans.size()&&rans[cnt].first==rans[cnt].second){
		if(rans[cnt].first==s) break;
		cnt++;
	}
	pair<int,int> need={cnt,cnt};
	int mx=-1;
	for(int i=cnt; i<(int)rans.size(); i++){
		if(rans[i].second>mx){
			mx=rans[i].second;
			need.second=i;
		}
	}
	vector<pair<int,long long> > adj[2][n+5];
	stack<pair<int,int> > st;
	int prev[n+5];
	memset(prev,-1,sizeof(prev));
	for(int i=0; i<n; i++){
		if(prev[grp[i]]!=-1){
			while(!st.empty()&&st.top().first>=prev[grp[i]]){
				if(st.top().second!=grp[i]){
					adj[0][grp[i]].push_back({st.top().second,0});
					adj[1][st.top().second].push_back({grp[i],0});
				}
				st.pop();
			}
		}
		prev[grp[i]]=i;
		st.push({i,grp[i]});
		if(i<n-1&&grp[i]!=grp[i+1]){
			adj[0][grp[i]].push_back({grp[i+1],1});
			adj[0][grp[i+1]].push_back({grp[i],1});
			adj[1][grp[i]].push_back({grp[i+1],1});
			adj[1][grp[i+1]].push_back({grp[i],1});
		}
	}
	deque<pair<int,long long> > dq;
	long long dist[3][n+5];
	memset(dist,-1,sizeof(dist));
	for(int i=0; i<3; i++){
		if(i==0) dq.push_back({grp[s],0});
		else if(i==1) dq.push_back({need.first,0});
		else dq.push_back({need.second,0});
		while(!dq.empty()){
			int a=dq.front().first;
			long long b=dq.front().second;
			dq.pop_front();
			if(dist[i][a]!=-1) continue;
			dist[i][a]=b;
			for(auto j:adj[i>0][a]){
				if(dist[i][j.first]!=-1) continue;
				if(j.second==0) dq.push_front({j.first,b});
				else dq.push_back({j.first,b+1});
			}
		}
	}
	long long ex=1e16;
	for(int i=0; i<=n; i++){
		if(dist[0][i]==-1||dist[1][i]==-1||dist[2][i]==-1) continue;
		ex=min(ex,dist[0][i]+dist[1][i]+dist[2][i]);
	}
	return max(ans+ex*2ll,0LL);
}