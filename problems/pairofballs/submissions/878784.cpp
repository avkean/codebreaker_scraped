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
	
	int n,m;cin>>n>>m;
	vector<vi>balls(m+1);
	
	fr(i,1,m)
	{
		cin>>t1;
		fr(ii,1,t1){cin>>t2;balls[i].pb(t2);}
	}
	
	vector<vi>attop(n+1);
	vector<int>ca(m+1,1);
	int amt=0;
	queue<int>tbt;
	fr(i,1,m)
	{
		attop[balls[i][0]].pb(i);
		if(attop[balls[i][0]].size()==2){tbt.push(balls[i][0]);}
	}
	
	//c1;
	while(!tbt.empty())
	{
		int curr=tbt.front();
		//debu(curr);
		tbt.pop();
		for(int chan:attop[curr])
		{
			//debu(chan);
			if(ca[chan]==balls[chan].size())amt++;
			else
			{
				int nx=balls[chan][ca[chan]];
				attop[nx].pb(chan);
				if(attop[nx].size()==2)tbt.push(nx);
				ca[chan]++;
			}
		}
	}
	
	if(amt==m)cout<<"Yes\n";
	else cout<<"No\n";
}


