#include "jumps.h"
#include <bits/stdc++.h>
using namespace std;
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
//named local and global variable the same thing smh
//GYATT STOP MIXING UP POSITION AND HEIGHT OMIGYATT

int n,lgn=1;
vector<pii>parent;
vi tree1,tree2,treel,treer;
vector<vi> twok1,twok2,twokl,twokr;
vi self,h,leftpar;

void getdec(vector<vi>& twok, vi& tree)
{
	//c3;
	for(int i=1;i<=n;i++)twok[i][0]=tree[i];
	for(int i=1;i<=lgn;i++)
	{
		for(int ii=1;ii<=n;ii++)
		{
			int par=twok[ii][i-1];
			if(par==0)continue;
			twok[ii][i]=twok[par][i-1];
		}
	}//c4;
}

void init(int N, vector<int> H) 
{
	n=N;
	h.pb(0);for(int x:H)h.pb(x);
	parent.resize(n+1);
	self.resize(n+1);fr(i,1,n)self[i]=i;
	
	stack<pii>stuffs;
	for(int i=1;i<=n;i++)
	{
		while(!stuffs.empty()&&stuffs.top().ff<h[i]){stuffs.pop();}
		parent[i].ff=stuffs.empty()?0:stuffs.top().ss;
		stuffs.push(mp(h[i],i));
	}

	stuffs=stack<pii>();
	for(int i=n;i>=1;i--)
	{
		while(!stuffs.empty()&&stuffs.top().ff<h[i]){stuffs.pop();}
		parent[i].ss=stuffs.empty()?0:stuffs.top().ss;
		//if(i==4)debu2(stuffs.top().ff,stuffs.top().ss);
		stuffs.push(mp(h[i],i));		
	}
	
	//fr(i,1,n){debu2(parent[i].ff,parent[i].ss);}
	
	tree1.resize(n+1);tree2.resize(n+1);
	treel.resize(n+1);treer.resize(n+1);
	
	fr(i,1,n){treel[i]=parent[i].ff;treer[i]=parent[i].ss;}
	
	for(int i=1;i<=n;i++)
	{
		tree1[i]=h[parent[i].ff]>h[parent[i].ss]?parent[i].ff:parent[i].ss;
		tree2[i]=h[parent[i].ff]>h[parent[i].ss]?parent[i].ss:parent[i].ff;
	}
	
	//fr(i,1,n)debu2(tree1[i],tree2[i]);
	
	int t1=1;
	while(t1<n){t1*=2;lgn++;}
	
	twok1.resize(n+1,vi(lgn+1,0));twok2.resize(n+1,vi(lgn+1,0));
	twokl.resize(n+1,vi(lgn+1,0));twokr.resize(n+1,vi(lgn+1,0));
	
	//c2;
	getdec(twok1,tree1);getdec(twok2,tree2);getdec(twokl,treel);getdec(twokr,treer);
	leftpar.resize(n+1);
	fr(i,1,n){leftpar[i]=parent[i].ff;}
}

pii searcher(int s, int e, vector<vi>& twok, bool lt, vi&compy)
{
	int ans=0;
	for(int i=lgn;i>=0;i--)
	{
		if(twok[s][i]!=0&&(lt?compy[twok[s][i]]<=compy[e]:compy[twok[s][i]]>=compy[e]))
		{
			ans+=(1<<i);
			s=twok[s][i];
		}
	}
	
	return mp(s,ans);
}

int minimum_jumps(int A, int B, int C, int D) 
{
	//c1;
	A++;B++;C++;D++;
	
	pii t1=searcher(C,D,twokr,true,self);
	
	int t4=parent[t1.ff].ff;t4++;
	if(t4>B){return -1;}
	
	t1=searcher(B,max(t4,A),twokl,false,self);
	int star=t1.ff; //starting point
	
	leftpar[0]=star;
	t1=searcher(C,0,twokr,false,leftpar);
	int fn=leftpar[t1.ff]>=star?twokr[t1.ff][0]:t1.ff;
	
	pii t2=searcher(star,fn,twok1,true,h);
	pii t3=searcher(t2.ff,fn,twok2,true,h);
	
	int ans=INT_MAX;
	if(twokr[twok1[t2.ff][0]][0]<=D&&(twokr[twok1[t2.ff][0]][0]!=0&&twok1[t2.ff][0]!=0))ans=t2.ss+2;
	ans=min(ans,t2.ss+t3.ss);
	
	return ans;
}

//1: find jumpiest treer from C (x<=D)
//2: find jumpiest treel from B (x>=(left_x1+1 and A))
//3: find jumpiest treer from C (left_parent_x>=x2 then up one)
//4: find jumpiest tree1 from x2 <= x3 => from here: either go up one and see if can reach or do small jumps to reach :D
