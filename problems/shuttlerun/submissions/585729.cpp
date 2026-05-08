#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define mp make_pair
#define pii pair<int,int>
#define ss second
#define ff first
#define piii pair<int,pii>
#define debu(x) (cerr << #x  << " = "<< x << "\n")
#define debu2(x,y) (cerr << #x  << " = "<< x << " " << #y << " = " << y << "\n")
#define debu3(x,y,z) (cerr << #x  << " = "<< x << " " << #y << " = " << y << " " << #z << " = " << z<< "\n")

#define defN 100001
vector<pii>lefts,rights;
//vector<int>visited(defN,false);

int solver(bool toleft)
{
	int currat=0,ans=0,currl=0, currr=0;
	while (true)
	{
		if(toleft)
		{
			if(currl>=lefts.size()||lefts[currl].ff<=currat)break;
			ans+=abs(currat-lefts[currl].ff);currat=lefts[currl].ff;
			currl++;//visited[lefts.top().ss]=true;
			//debu(lefts.top().ss);
		}
		else
		{
			if(currr>=rights.size()||rights[currr].ff>=currat)break;
			ans+=abs(currat-rights[currr].ff);currat=rights[currr].ff;
			currr++;//visited[rights.top().ss]=true;
			//debu(rights.top().ss);
		}
		toleft=1-toleft;
	}
	ans+=abs(currat);
	return ans;
}

signed main()
{
	int t1,t2,t3,t4;
	int n;cin>>n;

	for(int a=1;a<=n;a++)
	{
		cin>>t1>>t2;
		lefts.pb(mp(t1,a));
		rights.pb(mp(t2,a));
	}
	sort(lefts.begin(),lefts.end(),greater<pii>());
	sort(rights.begin(),rights.end());
	
	bool toleft=false;
	int ans=solver(toleft);//debu(ans);
	toleft=true;//fill(visited.begin(),visited.end(),false);
	ans=max(ans,solver(toleft));//debu(ans);
	cout<<ans;
}


//repeat for both goleftfirst&gorightfirst:
//sort by rights: smallest rights
//sort by lefts: largest lefts
//alternate!! :DD -> go extremes
//then, go back to 0 slay

//1: it is always better to go alt left rights
//2: it is always better to go as far as you can :)
//-> exchange: go not as left will be less opt than go all left by diff
//-> 2*diff at most, the earlier the better -> earlier there r still opp dirs to go back to 

