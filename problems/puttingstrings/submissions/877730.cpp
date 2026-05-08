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
#define fr(i,x,y) for(int i=x;i<=y;i++)

//can u set merge this out QwQ
//prefix?!?!?!
//go one directional -> all edges must be fufilled
//wait wth this is so cool omiGYATT

void dfs(int cn, vector<vector<pii>>& adjlist, vector<int>&ans)
{
	for(pii to:adjlist[cn])
	{
		int shld=ans[cn]^to.ss;
		if(ans[to.ff]==-1)
		{
			ans[to.ff]=shld;
			dfs(to.ff,adjlist,ans);
		}
		else
		{
			if(ans[to.ff]!=shld){cout<<-1;exit(0);}
		}
	}
}

signed main()
{
    int t1,t2,t3,t4;
    mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    //ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	int n,q;cin>>n>>q;
	
	vector<vector<pii>>adjlist(n+1);
	vector<int>ans(n+1,-1);
	
	while(q--)
	{
		cin>>t1>>t2>>t3;
		adjlist[t1-1].pb(mp(t2,t3));
		adjlist[t2].pb(mp(t1-1,t3));
	}
	
	for(int i=0;i<=n;i++)
	{
		if(ans[i]!=-1)continue;
		ans[i]=0;
		dfs(i,adjlist,ans);
	}
	
	int curr=0;
	vector<int>tbp(n+1);
	for(int i=1;i<=n;i++)
	{
		if(curr==ans[i])
		{
			tbp[i]=0;
		}
		else
		{
			tbp[i]=1;
		}
		curr=ans[i];
	}
	
	for(int i=1;i<=n;i++){cout<<tbp[i]<<" ";}
}


