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
#define ld long double
#define defN 500001
#define pdi pair<ld,int>

vector<int>c(defN),w(defN);
int n,l,h;

inline bool checkers(ld x)
{
	deque<pdi>dq;
	int cc=0,cw=0;
	vector<ld>vals(n+1);vals[0]=0;
	for(int i=1;i<=n;i++)
	{
		cc+=c[i];cw+=w[i];
		if(i>=l)
		{
			while(!dq.empty()&&(dq.back().ff<=vals[i-l]))dq.pop_back();
			dq.pb(mp(vals[i-l],i-l));
		}
		while(!dq.empty()&&(i-dq.front().ss>h))dq.pop_front();
		vals[i]=x*cw-cc;
		if(dq.empty())continue;
		if(dq.front().ff>=vals[i])return true;
	}
	return false;
}

signed main()
{
    int t1,t2,t3,t4;
    mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	cin>>n>>l>>h;
	
	for(int i=1;i<=n;i++){cin>>c[i]>>w[i];}
	
	ld hi=1e6+1,lo=0,mid;
	while(hi-lo>1e-10)
	{
		mid=lo+(hi-lo)/(ld)2;
		//cout<<fixed<<setprecision(11)<<mid<<"\n";
		if(checkers(mid))lo=mid;
		else hi=mid;
	}
	cout<<fixed<<setprecision(11)<<lo;
}


