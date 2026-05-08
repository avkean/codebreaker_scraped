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
//agh u gotta remove everything from your righties when u can, not js the top bc this might disadvantage ur lefties gyattdamn :(
//moved stuff from toright to toleft even if thing did not exist in toright.... TvT

signed main()
{
    int t1,t2,t3,t4;
    mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    //ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	int n;cin>>n;
	vector<int>dists(n+1),costs(n+1);
	fr(i,1,n){cin>>dists[i];dists[i]*=2;}
	fr(i,1,n){cin>>costs[i];}
	
	vector<pii>stuffs;
	fr(i,1,n){stuffs.pb(mp(costs[i],i));}
	sort(stuffs.begin(),stuffs.end(),greater<pii>());
	//for(pii xx:stuffs)cout<<xx.ff<<" "<<xx.ss<<"\n";
	
	set<pii,greater<pii>>toright,toleft;
	fr(i,1,n){toright.insert(mp(costs[i]+dists[i],i));}
	
	int rightmost=0,ans=0;
	int ca=1;
	for(int i=1;i<=n;i++)
	{
		//debu(i);
		while(ca<=n&&dists[ca]<=rightmost)
		{
			int kk=toright.erase(mp(dists[ca]+costs[ca],ca));
			if(kk)toleft.insert(mp(costs[ca],ca));
			ca++;
		}
		/*debu(toright.size());
		for(pii xx:toright){debu2(xx.ff,xx.ss);}
		debu(toleft.size());
		for(pii xx:toleft){debu2(xx.ff,xx.ss);}*/

		t1=0;t2=0;
		if(!toright.empty())t1=(*toright.begin()).ff-rightmost;
		if(!toleft.empty())t2=(*toleft.begin()).ff;
		t3=ans+max(t1,t2);
		cout<<t3<<"\n";
		
		ans+=stuffs[i-1].ff;
		int curr=stuffs[i-1].ss;
		if(dists[curr]>rightmost)
		{
			//c1;
			ans+=dists[curr]-rightmost;
			rightmost=dists[curr];
		}
		toright.erase(mp(costs[curr]+dists[curr],curr));
		toleft.erase(mp(costs[curr],curr));
		//debu2(toright.size(),toleft.size());
	}
	
}


