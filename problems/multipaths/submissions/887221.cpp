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
#define c3 {cerr << "Checkpoint 3! \n\n";cerr.flush();}
#define c4 {cerr << "Checkpoint 4! \n\n";cerr.flush();}
#define vi vector<int>
#define vpii vector<pii>
#define fr(i,x,y) for(int i=x;i<=y;i++)
//FAH THE ORDER OF APPEARANCE IN EACH PAIR DOESNT MATTER U NEED TO DIVIDE AMOUNT BY 2 FAHHH
#define defN 100001
int lgn,n;

vector<int>tbp(defN);
vector<piii>queries(defN);
vector<vi>bylca(defN);
vector<vi>aj(defN);
vector<int>par(defN);
vector<vi>ch(defN);
vector<pii>ord(defN);
vector<int>depth(defN);

vector<int>fenny(defN+5);
int cnt;

int query(int pos)
{
	int ans=0;
	while(pos>0)
	{
		ans+=fenny[pos];
		pos-=lsb(pos);
	}
	return ans;
}

void update(int s, int e, int val)
{
	while(s<=(n+1))
	{
		fenny[s]+=val;
		s+=lsb(s);
	}
	e++;
	while(e<=(n+1))
	{
		fenny[e]-=val;
		e+=lsb(e);
	}
}

void dfs(int cn, int cd)
{
	depth[cn]=cd;ord[cn].ff=++cnt;
	for(int to:aj[cn])
	{
		if(par[to]!=0)continue;
		par[to]=cn;ch[cn].pb(to);
		dfs(to,cd+1);
	}
	ord[cn].ss=cnt;
}

void dfss(int cn)
{
	for(int to:ch[cn]){dfss(to);}
	for(int x:bylca[cn])
	{
		tbp[x]-=query(queries[x].ss.ff);
		tbp[x]-=query(queries[x].ss.ss);
	}
	
	int sz=ord[cn].ss-ord[cn].ff+1;
	update(ord[cn].ff,ord[cn].ss,sz*(sz-1));
	//debu2(cn,(sz*(sz-1)));
	
	for(int child:ch[cn])
	{
		int t5=ord[child].ss-ord[child].ff+1;
		update(ord[child].ff,ord[child].ss,-(2*t5*sz-t5*t5-t5));
		//debu2(child,(-2*t5*sz-t5*t5-t5));
	}
}

void lift(int &cn, int amt, vector<vi>&twok)
{
	for(int i=0;i<=lgn;i++)
	{
		if((1<<i)&amt)cn=twok[cn][i];
	}
}

signed main()
{
    int t1,t2,t3,t4;
    mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    //ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
 
	cin>>n;
	for(int i=1;i<n;i++)
	{
		cin>>t1>>t2;
		aj[t1].pb(t2);aj[t2].pb(t1);
	}
	
	par[1]=-1;
	dfs(1,0);
	
	lgn=1;t1=1;
	while(t1<n){lgn++;t1*=2;}
	
	vector<vi>twok(n+1,vi(lgn+1,-1));
	fr(i,1,n){twok[i][0]=par[i];}
	
	fr(i,1,lgn)
	{
		fr(ii,1,n)
		{
			t1=twok[ii][i-1];
			if(t1!=-1)twok[ii][i]=twok[t1][i-1];
		}
	}
	
	int base=(n*(n-1)); //assuming all have size n
	int q;cin>>q;
	
	fr(qno,1,q)
	{
		cin>>t1>>t2;
		
		if(t1==t2){tbp[qno]=0;continue;}
		if(depth[t1]>depth[t2])swap(t1,t2);
		
		int c1=t1,c2=t2;
		queries[qno].ss=mp(ord[t1].ff,ord[t2].ff);
		int l1=0,l2=depth[t2]-depth[t1];
		
		lift(c2,l2,twok);
		for(int ii=lgn;ii>=0;ii--)
		{
			if(twok[c1][ii]!=twok[c2][ii])
			{
				l1+=(1ll<<ii);l2+=(1ll<<ii);
				c1=twok[c1][ii];c2=twok[c2][ii];
			}
		}
		if(c1!=c2){l1++;l2++;}
		
		t4=t2;lift(t4,l2,twok);
		queries[qno].ff=t4;//lca
		bylca[t4].pb(qno);
		
		t3=t1;t4=t2;	
		int t5=n;
		if(l1!=0){lift(t3,l1-1,twok);t5-=ord[t3].ss-ord[t3].ff+1;}
		lift(t4,l2-1,twok);t5-=ord[t4].ss-ord[t4].ff+1;
		tbp[qno]=base-(t5*(t5-1));
		//debu((t5*(t5-1)));
	}
	
	dfss(1);
	
	fr(i,1,q){cout<<tbp[i]/2<<"\n";}
}

//=> storing number of pairs that are still the same
//for each path on the cycle : path length * n * (n-1) is number that are stil the same 
//=> except... u need to deduct for those that aren't actually in your range
//=> if ur a path node => from fixedamt to (n-ext-correctchild)*(again-1)
//=> if ur the lca => from fixedamt to (n-child1-ch  ild2)*(again-1)
//its the same except for my lca => minus the 2 things before! (its subtree size)

//your cycle => how to calculate number of ppl in your tree not in the cycle fast?
//=> each person can eliminate at most 2 people => you can calculate all of these?? => if u do lazy prop mb (for a range of queries this thing is connected?)

//=> in order for an edge to be eliminated from your actual branches
//=> lca must be at least above you & one of the query amounts must be in your subtree
//for your insides : -= sz*(sz-1)

//for lca dun do => add out by self
//always assume parent disconnected                             
