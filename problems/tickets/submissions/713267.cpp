#include "tickets.h"
#include <bits/stdc++.h>
using namespace std;
#define mp make_pair
#define pii pair<int,int>
#define piii pair<int,pii>
#define ff first
#define ss second
#define pb push_back
#define debu(x) cerr<<#x<<" = "<<x<<"\n";
#define debu2(x,y) cerr<<#x<<" = "<<x<<" , "<<#y<<" = "<<y<<"\n";
#define pipi pair<pii,pii>

long long find_maximum(int k, vector<vector<int>>x) 
{
	#define int long long
	int n=x.size(),m=x[0].size();
	int ans=0;
	
	vector<pair<int,pipi>>things;
	for(int a=0;a<n;a++)
	{
		for(int b=m-1;b>=m-k;b--)
		{
			ans+=x[a][b];
			things.pb(mp(x[a][b]+x[a][k-1-(m-1-b)],mp(mp(a,b),mp(a,k-1-(m-1-b)))));
		}
	}
	
	sort(things.begin(),things.end());
	vector<vector<int>>takeassmallest(n,vector<int>(m,-1));
	for(pair<int,pipi> thing:things)
	{
		takeassmallest[thing.ss.ff.ff][thing.ss.ff.ss]=0;
	}
	
	for(int i=0;i<things.size()/2;i++)
	{
		ans-=things[i].ff;
		takeassmallest[things[i].ss.ff.ff][things[i].ss.ff.ss]=-1;
		takeassmallest[things[i].ss.ss.ff][things[i].ss.ss.ss]=1;
	}
	
	vector<vector<pii>>formin(n),formax(n);
	for(int a=0;a<n;a++)
	{
		for(int b=0;b<m;b++)
		{
			if(takeassmallest[a][b]==1)
			{
				formin[a].pb(mp(a,b));
			}
			if(takeassmallest[a][b]==0)
			{
				formax[a].pb(mp(a,b));
			}
		}
	}
	
	priority_queue<pii>mostmax,mostmin;
	for(int a=0;a<n;a++)
	{
		if(formin[a].size()!=0)mostmin.push(mp(formin[a].size(),a));
		if(formax[a].size()!=0)mostmax.push(mp(formax[a].size(),a));
	}
	
	vector<vector<int32_t>>foreach(n,vector<int32_t>(m,-1));
	for(int a=0;a<k;a++)
	{
		vector<pii>putback1;
		for(int b=0;b<n/2;b++)
		{
			int t1,t2;tie(t1,t2)=mostmax.top();
			mostmax.pop();
			if(t1!=1)putback1.pb(mp(t1-1,t2));
			int t3=formax[t2].size()-t1;
			foreach[t2][formax[t2][t3].ss]=a;
		}
		for(pii ee:putback1)mostmax.push(ee);
		vector<pii>putback2;
		for(int b=0;b<n/2;b++)
		{
			int t1,t2;tie(t1,t2)=mostmin.top();
			mostmin.pop();
			if(t1!=1)putback2.pb(mp(t1-1,t2));
			int t3=formin[t2].size()-t1;
			foreach[t2][formin[t2][t3].ss]=a;
		}
	}
	
	allocate_tickets(foreach);
	#undef int 
	return ans;
}