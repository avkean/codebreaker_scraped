#include <bits/stdc++.h>
using namespace std;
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
typedef long long ll;
#define vll vector<ll>
#define vi vector<int>
#define fr(i,x,y) for(int i=x;i<=y;i++)
#define defN 3000001

//literally js merge am i blind

ll n,p,k;
vector<vll>adjlist(defN),childlist(defN);
vector<bool>visited(defN);
vector<vll>lens(defN);
ll depsum=0;
vector<ll>szs(defN);

ll dfs(ll cn, ll dep)
{
	ll cs=1;
	visited[cn]=true;
	depsum+=dep;
	
	for(ll to:adjlist[cn])
	{
		if(visited[to])continue;
		childlist[cn].pb(to);
		cs+=dfs(to,dep+1);
	}
	
	szs[cn]=cs;
	return cs;
}

ll ans=0;
ll merger(ll cn)
{
	lens[cn].pb(1);
	ll mine=cn;
	
	for(ll child:childlist[cn])
	{
		ll urs=merger(child);
		if(lens[urs].size()>lens[mine].size()){swap(urs,mine);}
		
		vector<pair<ll,ll>>addons;
		for(int i=0;i<lens[urs].size();i++)
		{
			ll t2=lens[urs].end()[-1-i];
			if(i>k)break;
			if(k-i+1<=lens[mine].size())ans+=(t2*(lens[mine].end()[-1-(k-i)]));
			addons.pb(mp(i,t2));
		}
		
		for(pair<ll,ll> xx:addons)
		{
			lens[mine].end()[-1-xx.ff]+=xx.ss;
		}
	}
			
	lens[mine].pb(0);
	return mine;
}

ll finans=0;

void searcher(ll cn, ll val)
{
	finans+=val;
	for(ll to:childlist[cn])
	{
		searcher(to,val-szs[to]+(n-szs[to]));
	}
}


long long find_cost(int N, int P, int K, int A[], int B[])
{
	n=N;p=P;k=K;
	fr(i,0,n-2)
	{
		adjlist[A[i]].pb(B[i]);
		adjlist[B[i]].pb(A[i]);
	}
	
	//c1;
	dfs(1,0);
	//c2;
	merger(1);
	//c3;
	searcher(1,depsum);
	
	ll zhen=finans/2+ans*(p-k);
	//debu2(finans,ans);
	return zhen;
}