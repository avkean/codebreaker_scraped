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


signed main()
{
    int t1,t2,t3,t4;
    mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    //ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	int n,l;cin>>n>>l;
	vi num(n+1);fr(i,1,n){cin>>num[i];}
	vector<pii>dp(n+1);
	
	int cp=0;
	set<pii>preffys;
	vector<pii>tbp;
	
	for(int i=n;i>=1;i--)
	{
		cp+=num[i];
		if(cp<=l){dp[i]=mp(1,cp);}
		else
		{
			t1=cp-l;
			auto fr=preffys.lower_bound(mp(t1,-1));
			int frr=(*fr).ss;
			dp[i]=mp(dp[frr].ff+1,dp[frr].ss);
		}
		preffys.insert(mp(cp,i));
		
		tbp.pb(dp[i]);
	}
	
	reverse(tbp.begin(),tbp.end());
	for(pii x:tbp)
	{
		cout<<x.ff<<" "<<x.ss<<"\n";
	}
}

