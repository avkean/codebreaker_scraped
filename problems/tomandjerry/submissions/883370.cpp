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
#define defN 100001

//gahk somehow forgot to do x1=lift(x1) rather than just lift(x1) omigyatt
//i keep taking the variable itself rather than preorder[variable]/depth[variable], etc. ???
//bruh ur preorder adds one to curr after assigning your preorder so ur parents' postorder is one too large :(

vector<vi>ch(defN),aj(defN);
vector<int>par(defN),md(defN);
vector<set<pii,greater<pii>>>chd(defN);
vector<int>me(defN);
vector<pii>sb(defN);
vector<int>depth(defN);
int curr=0;
#define lgn 18

void dfs(int cn)
{
	curr++;sb[cn].ff=curr;
	for(int to:aj[cn])
	{
		if(par[to]!=0)continue;
		par[to]=cn;ch[cn].pb(to);
		dfs(to);
	}
	sb[cn].ss=curr;
}

int dfss(int cn)
{
	int cd=0;
	chd[cn].insert(mp(cd,cn));
	for(int to:ch[cn])
	{
		int t1=dfss(to);
		cd=max(cd,t1);
		chd[cn].insert(mp(t1,to));
	}
	md[cn]=cd;
	return cd+1;
}

void dfsss(int cn, int cd)
{
	depth[cn]=cd;
	for(int to:ch[cn])
	{
		chd[cn].erase(mp(md[to]+1,to));
		me[to]=max((*chd[cn].begin()).ff,me[cn])+1;
		chd[cn].insert(mp(md[to]+1,to));
		dfsss(to,cd+1);
	}
}

int lift(int cn, int amt, vector<vi>& twok)
{
	for(int i=0;i<=lgn;i++)
	{
		if((1ll<<i)&amt)cn=twok[cn][i];
		//if(cn==-1){int t1=3/0;}
	}
	return cn;
}

signed main()
{
    int t1,t2,t3,t4;
    mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    //ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	int n,q;cin>>n>>q;
	for(int i=1;i<n;i++)
	{
		cin>>t1>>t2;
		aj[t1].pb(t2);
		aj[t2].pb(t1);
	}
	
	par[1]=-1;
	dfs(1);
	dfss(1);
	dfsss(1,0);
	
	vector<vi>twok(n+1,vi(lgn+1,-1));
	fr(i,1,n){twok[i][0]=par[i];}
	
	for(int i=1;i<=lgn;i++)
	{
		for(int ii=1;ii<=n;ii++)
		{
			t1=twok[ii][i-1];
			if(t1==-1)continue;
			twok[ii][i]=twok[t1][i-1];
		}
	}
	
	/*for(int i=1;i<=n;i++)
	{
		debu2(i,ch[i].size());
		rangeout(ch[i],0,(int)ch[i].size()-1);
	}*/

	while(q--)
	{
		cin>>t1>>t2;
		if(t1==t2){cout<<0<<"\n";continue;}
		
		int mid,dist=abs(depth[t1]-depth[t2]);
		int x1=t1,x2=t2;
		
		if(depth[x1]<depth[x2])swap(x1,x2);
		x1=lift(x1,dist,twok);
		//debu(dist);debu2(x1,x2);
		
		for(int i=lgn;i>=0;i--)
		{	
			if(twok[x1][i]!=twok[x2][i])
			{
				x1=twok[x1][i];
				x2=twok[x2][i];
				dist+=((1ll<<i)*2);
			}
		}
		//debu3(dist,x1,x2);
		if(x1!=x2)dist+=2;
		
		if(depth[t1]>depth[t2])mid=lift(t1,(dist/2)+1,twok);
		else mid=lift(t2,(dist-1)/2,twok);
		//debu2(dist,(dist-1)/2);
		
		bool toin=(sb[t1].ff>=sb[mid].ff&&sb[t1].ff<=sb[mid].ss);
		//bool jein=(t2>=sb[mid].ff&&t2<=sb[mid].ss);
		//debu2(t1,t2);
		//debu2(dist,mid);
		//debu3(sb[t1].ff,sb[mid].ff,sb[mid].ss);
		//debu(toin);
		
		int ans;
		if(!toin){ans=md[mid];} 
		else
		{
			ans=me[mid];
			t3=(*chd[mid].begin()).ss;
			if(sb[t1].ff>=sb[t3].ff&&sb[t1].ff<=sb[t3].ss){t3=(*next(chd[mid].begin())).ff;}
			else {t3=(*chd[mid].begin()).ff;}
			ans=max(ans,t3);
		}	
		
		ans+=(dist/2)+1;
		
		cout<<ans<<"\n";
	}
}

	
