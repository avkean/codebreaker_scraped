#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define mp make_pair
#define lsb(x) (x&(-x))
#define pii pair<int,int>
#define ss second
#define ff first
#define piii pair<int,pii>
#define debu(x) (cerr << #x  << " = "<< x << "\n")
#define debu2(x,y) (cerr << #x  << " = "<< x << " " << #y << " = " << y << "\n")
#define debu3(x,y,z) (cerr << #x  << " = "<< x << " " << #y << " = " << y << " " << #z << " = " << z<< "\n")
#define bitout(x,y) {\
	cerr << #x << " : ";\
	for (int justforbits = y; justforbits >=0; justforbits--)cout << (((1 << justforbits) & x)>=1);\
	cout << "\n";\
}
#define rangeout(j,rangestart,rangeend) {\
	cerr << "outputting " << #j<< ":\n";\
	for (int forrang = rangestart; forrang <= rangeend; forrang++)cerr << j[forrang] << " ";\
	cerr<<"\n";\
}
#define c1 {cerr << "Checkpoint 1! \n\n";cerr.flush();}
#define c2 {cerr << "Checkpoint 2! \n\n";cerr.flush();}
#define c3 {cerr << "Checkpoint 3! \n\n";cerr.flush();}
#define c4 {cerr << "Checkpoint 4! \n\n";cerr.flush();}
#define vi vector<int>
#define vpii vector<pii>
#define fr(i,x,y) for(int i=x;i<=y;i++)

vector<pii>dir={{0,-1},{1,0},{-1,0},{0,1}};
vector<char>dir2={'L','D','U','R'};

signed main()
{
    int t1,t2,t3,t4;
    mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    //ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	int n,q;cin>>n>>q;
	
	vector<pii>queries;
	vector<vector<char>>grid(n+1,vector<char>(n+1,'?'));
	vector<vector<vector<pii>>>adj(n+2,vector<vector<pii>>(n+2));
	
	for(int i=1;i<=q;i++)
	{
		char t5;
		cin>>t1>>t2>>t5;
		queries.pb(mp(t1,t2));
		grid[t1][t2]=t5;
	}
	
	int ans=n*n+4*n;
	vector<vector<bool>>visited(n+2,vector<bool>(n+2,false));
	
	fr(i,1,n)
	{
	    fr(ii,1,n)
		{
			fr(j,0,3)
			{
				if(grid[i][ii]=='?'||grid[i][ii]==dir2[j])
				{
					int nr=i+dir[j].ff,nc=ii+dir[j].ss;
					adj[nr][nc].pb(mp(i,ii));
				}
			}
		}
	}
	
	queue<pii>tbq;
	for(int i=1;i<=n;i++)
	{
		tbq.push(mp(0,i));
		tbq.push(mp(n+1,i));
		tbq.push(mp(i,0));
		tbq.push(mp(i,n+1));
	}
	
	vector<int>tbp(q+1,0);
	while(!tbq.empty())
	{
		int cr=tbq.front().ff,cc=tbq.front().ss;
		tbq.pop();
		
		if(visited[cr][cc])continue;
		visited[cr][cc]=true;ans--;
		
		for(pii to:adj[cr][cc])
		{
			if(visited[to.ff][to.ss])continue;
			tbq.push(to);
		}
	}
	tbp[q]=ans;
	
	for(int i=q-1;i>=0;i--)
	{
		int cr=queries[i].ff,cc=queries[i].ss;
		bool troo=false;
		for(pii to:dir)
		{
			int nr=cr+to.ff,nc=cc+to.ss;
			adj[nr][nc].pb(mp(cr,cc));
			
			if(visited[nr][nc])troo=true;
		}
		
		queue<pii>tbv;
		if(troo&&!visited[cr][cc]){tbv.push(mp(cr,cc));}
		
		while(!tbv.empty())
		{
			int xr=tbv.front().ff,xc=tbv.front().ss;tbv.pop();
			if(visited[xr][xc])continue;
			visited[xr][xc]=true;ans--;
			
			for(pii to:adj[xr][xc])
			{
				if(visited[to.ff][to.ss])continue;
				tbv.push(mp(to.ff,to.ss));
			}
		}
		tbp[i]=ans;
	}
	
	for(int i=1;i<=q;i++){cout<<tbp[i]<<"\n";}
}

