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
	cerr << "outputting" << #j<< ":\n";\
	for (int forrang = rangestart; forrang <= rangeend; forrang++)cerr << j[forrang].ff<<" "<<j[forrang].ss << "\n";\
	cerr<<"\n";\
}
#define c1 {cerr << "Checkpoint 1! \n\n";cerr.flush();}
#define c2 {cerr << "Checkpoint 2! \n\n";cerr.flush();}
#define c3 {cerr << "Checkpoint 3! \n\n";cerr.flush();}
#define c4 {cerr << "Checkpoint 4! \n\n";cerr.flush();}
pii operator-(pii a, pii b){return pii(a.ff-b.ff,a.ss-b.ss);}

int cross(pii a, pii b)
{
	return(a.ss*b.ff-b.ss*a.ff);
}

void findhull(vector<pii>& hull, vector<pii>& points)
{
	for(int ca=2;ca<points.size();ca++)
	{
		pii curr=points[ca];
		while(hull.size()>=2&&cross(curr-hull.end()[-2],hull.back()-hull.end()[-2])>=0)
		{
			hull.pop_back();
		}
		hull.pb(curr);
	}
}

double fin(pii fir, pii sec, int x)
{
	double ydiff=sec.ss-fir.ss,xdiff=sec.ff-fir.ff;
	double retno=fir.ss;
	double needmore=x-fir.ff;
	retno+=(needmore/xdiff*ydiff);
	//cout<<setprecision(10)<<retno<<"\n";
	return retno;
}

signed main()
{
    int t1,t2,t3,t4;
    mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    //ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	int n,m;cin>>n>>m;
	vector<pii>points;
	while(n--)
	{
		cin>>t1>>t2;
		points.pb(mp(t1,t2));
	}
	
	sort(points.begin(),points.end());
	points.erase(unique(points.begin(),points.end()),points.end());
	
	vector<pii>upper,lower;
	if(points.size()==1||points.size()==2){upper=points;lower=points;}
	else
	{
		upper.pb(points[0]);upper.pb(points[1]);
		findhull(upper,points);
		
		sort(points.begin(),points.end(),greater<pii>());
		lower.pb(points[0]);lower.pb(points[1]);
		findhull(lower,points);
		reverse(lower.begin(),lower.end());
	}
	
	//rangeout(lower,0,lower.size()-1);
	//rangeout(upper,0,upper.size()-1);
	vector<bool>ans;
	while(m--)
	{
		int mx,my;
		cin>>mx>>my;
		if(mx<upper[0].ff||mx>upper.back().ff)
		{
			ans.pb(0);continue;
		}
		
		int foru,forl;
		
		t1=(upper_bound(upper.begin(),upper.end(),mp(mx,0ll))-upper.begin());
		foru=fin(upper[t1-1],upper[t1],mx);
		
		t1=(upper_bound(lower.begin(),lower.end(),mp(mx,0ll))-lower.begin());
		forl=ceil(fin(lower[t1-1],lower	[t1],mx));
		
		if(my<=foru&&my>=forl){ans.pb(1);}
		else{ans.pb(0);}
	}
	
	for(bool i:ans)cout<<i;
}


