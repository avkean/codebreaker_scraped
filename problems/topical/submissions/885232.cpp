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
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int n,k;cin>>n>>k;
	
	vector<priority_queue<pii,vector<pii>,greater<pii>>>pq(k+1);
	for(int i=1;i<=n;i++)
	{
		fr(ii,1,k){cin>>t1;pq[ii].push(mp(t1,i));}
	}
	
	vector<vector<int>>ups(n+1,vi(k+1));
	fr(i,1,n){fr(ii,1,k){cin>>ups[i][ii];}}
	vi cnt(n+1,0);
	
	vector<int>amt(k+1,0);
	bool troo=true;
	int ans=0;
	while(troo)
	{
		for(int i=1;i<=k;i++)
		{
			bool res=false;
			while(!pq[i].empty()&&pq[i].top().ff<=amt[i])
			{
				int curr=pq[i].top().ss;pq[i].pop();
				cnt[curr]++;
				if(cnt[curr]==k)
				{
					res=true;ans++;
					fr(ii,1,k){amt[ii]+=ups[curr][ii];}
					break;
				}
			}
			
			if(res)break;
			if(i==k){troo=false;}
		}
	}
	
	cout<<ans;
}


