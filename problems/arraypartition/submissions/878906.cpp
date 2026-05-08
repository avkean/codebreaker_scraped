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
#define defN 300001

//gyatt my brain is not functioning
//2 things cannot be in the same array

//dp:
//dp[pos][i!=1] => dp[pos-1][i-1] if can => u only got one choice
//dp[pos][1] => dp[pos-1][all possible] => no effect on first 2 
//stuff that matters = min,max,segno

//speedup?? =>  chop off all that cannot for >1 (queue)
//=> for one: go to previous guy and take best (minque) 

signed main()
{
    int t1,t2,t3,t4;
    //mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	int n,s,l;cin>>n>>s>>l;
	if(l>n){cout<<-1;exit(0);}
	vi nummys(n+1);
	set<int>stuffs;
	fr(i,1,n)
	{
		cin>>nummys[i];
		stuffs.insert(nummys[i]);
	}
	
	vi chopat(n+1,-1);
	set<pii>lower;
	set<pii,greater<pii>>upper;
	
	for(int i=1;i<=n;i++)
	{
		t1=nummys[i];
		int t2=-1;
		
		auto x=lower.lower_bound(mp(t1,0));
		if(x!=lower.begin()){x=prev(x);t2=(*x).ss;/*debu(t2);*/}
		
		x=upper.lower_bound(mp(t1,INT_MAX));
		if(x!=upper.begin()){x=prev(x);t2=max(t2,(*x).ss);/*debu((*x).ss);*/}
		
		chopat[i]=t2;                                                                                                                                                                                                                                                                                                                                                                                
		t1=nummys[i]-s;t2=nummys[i]+s;
		
		while(!lower.empty()&&((*prev(lower.end())).ff>=t2))lower.erase(prev(lower.end()));
		//debu(lower.size());
		lower.insert(mp(t2,i));
		while(!upper.empty()&&((*prev(upper.end())).ff<=t1))upper.erase(prev(upper.end()));
		//debu(upper.size());
		upper.insert(mp(t1,i));
		
		/*debu(i);
		for(pii k:lower)cout<<k.ff<<" "<<k.ss<<"\n";
		cout<<"\n";
		for(pii k:upper)cout<<k.ff<<" "<<k.ss<<"\n";
		cout<<"\n";*/
	}
	
	//rangeout(chopat,1,n);
	
	int cb=1;
	queue<pii>mithings;
	mithings.push(mp(1,1));
	
	for(int i=2;i<=n;i++)
	{
		t1=INT_MAX;
		if(mithings.empty()||mithings.front().ff>i-l);
		else
		{
			t1=mithings.front().ss;
		}
		
		mithings.push(mp(i,t1+1));
		
		while(!mithings.empty()&&(mithings.front().ff<=chopat[i]||mithings.front().ss>=INT_MAX))mithings.pop();
	}
	
	int ans=mithings.empty()?INT_MAX:mithings.front().ss;
	cout<<(ans>=INT_MAX?-1:ans);
}


