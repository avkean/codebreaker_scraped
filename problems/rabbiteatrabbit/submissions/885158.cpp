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


signed main()
{
    int t1,t2,t3,t4;
    mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    //ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);

	int n,k;cin>>n>>k;
	vi rab(n+1);
	for(int i=1;i<=n;i++){cin>>rab[i];rab[i]=max(0ll,rab[i]);}
	
	if(n==1){cout<<rab[1];return 0;}
	
	vector<vector<vector<int>>>dp(2,vector<vi>(n+1,vi(k+1,LLONG_MIN)));
	
	dp[0][1][1]=rab[1];
	fr(i,0,n){dp[0][i][0]=dp[1][i][0]=0;}
	
	for(int i=2;i<=n;i++)
	{
		for(int ik=1;ik<=k;ik++)
		{
			dp[0][i][ik]=max(dp[0][i-2][ik-1]+rab[i],dp[0][i-1][ik]);
			dp[1][i][ik]=max(dp[1][i-2][ik-1]+rab[i],dp[1][i-1][ik]);
		}
	}
	
	int ans=0;
	for(int i=1;i<=k;i++){ans=max(ans,max(dp[0][n-1][i],dp[1][n][i]));}
	cout<<ans;
}

