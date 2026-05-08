#include <bits/stdc++.h>
using namespace std;
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int N;
	if(!(cin>>N)) return 0;
	vector<int> parent(N+1);
	for(int i=1;i<=N;i++) cin>>parent[i];
	vector<vector<int>> child(N+1);
	for(int i=1;i<=N;i++)
		if(parent[i]!=0) child[parent[i]].push_back(i);
	vector<int> tin(N+1),tout(N+1),sz(N+1);
	int timer=0;
	vector<pair<int,int>> stack;
	for(int i=1;i<=N;i++)
		if(parent[i]==0) stack.emplace_back(i,0);
	while(!stack.empty())
	{
		auto p=stack.back();
		stack.pop_back();
		int v=p.first,st=p.second;
		if(st==0)
		{
			tin[v]=++timer;
			stack.emplace_back(v,1);
			for(int i=(int)child[v].size()-1;i>=0;i--) stack.emplace_back(child[v][i],0);
		}
		else
		{
			int s=1;
			for(int c:child[v]) s+=sz[c];
			sz[v]=s;
			tout[v]=timer;
		}
	}

	int Q;
	cin>>Q;
	while(Q--)
	{
		int M;
		cin>>M;
		vector<int> nodes(M);
		for(int i=0;i<M;i++) cin>>nodes[i];
		sort(nodes.begin(),nodes.end(),[&](int a,int b){return tin[a]<tin[b];});
		long long ans=0;
		int last_tout=0;
		for(int v:nodes)
		{
			if(tin[v]>last_tout)
			{
				ans+=sz[v];
				if(tout[v]>last_tout) last_tout=tout[v];
			}
		}
		cout<<ans<<"\n";
	}
	return 0;
}
