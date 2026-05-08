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

//funny aah phrasing in question when q = x then only do for i>x...
//AAAAAH U INSERTED SMTH INTO THE SET THEREBY CHANGING IT BEFORE DOING UR OTHER STUFFS WOGHGOGION

signed main()
{ 
    int t1,t2,t3,t4;
    mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    //ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	int n,m,q;cin>>n>>m>>q;
	set<pii>ranges;
	ranges.insert(mp(0,-1));
	ranges.insert(mp(LLONG_MAX,-1));
	
	int curr=0;
	map<int,int>vals;
	
	for(int i=1;i<=m;i++)
	{
		cin>>t1>>t2;int f1=t1,f2=curr;
		//for(pii xx:ranges)debu2(xx.ff,xx.ss);c1;
		auto et=ranges.upper_bound(mp(t1,LLONG_MAX));et--;
		auto it=(ranges.insert(mp(t1,(*et).ss==-1?-1:(*et).ss+(t1-(*et).ff)))).ff;
		
		auto ot=ranges.upper_bound(mp(t2,LLONG_MAX));ot--;
		if((*next(ot)).ff!=t2+1){ranges.insert(mp(t2+1,(*ot).ss==-1?-1:(*ot).ss+(t2+1)-(*ot).ff));}
		
		//for(pii xx:ranges)debu2(xx.ff,xx.ss);c1;
		
		while((*it).ff<=t2)
		{
			int amt=(*it).ss,pos=(*it).ff; 
			curr+=pos-t1;t1=pos;
			ot=it;it=next(it);ranges.erase(ot);
			
			if(amt!=-1){vals[curr-amt]+=(*it).ff-t1;}
		}
			
		ranges.insert(mp(f1,f2));
		curr+=t2-t1+1;
	}
	
	vector<pii>queries;
	fr(i,1,q){cin>>t1;queries.pb(mp(t1,i));}
	sort(queries.begin(),queries.end(),greater<pii>());
	
	//for(pii xx:vals)debu2(xx.ff,xx.ss);
	
	auto it=vals.rbegin();
	vector<int>tbp(q+1);
	curr=0;
	for(pii qq:queries)
	{
		qq.ff++;
		while(it!=vals.rend()&&(*it).ff>=qq.ff)
		{
			curr+=(*it).ss;it++;
		}
		tbp[qq.ss]=curr;
	}
	
	for(int i=1;i<=q;i++)cout<<tbp[i]<<" ";
}


