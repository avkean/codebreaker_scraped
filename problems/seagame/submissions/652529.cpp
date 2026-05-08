#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define mp make_pair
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
	for (int forrang = rangestart; forrang <= rangeend; forrang++)cerr << j[forrang] << " ";\
}
#define c1 {cout << "Checkpoint 1! \n\n";cout.flush();}
#define c2 {cout << "Checkpoint 2! \n\n";cout.flush();}
#define c3 {cout << "Checkpoint 3! \n\n";cout.flush();}
#define c4 {cout << "Checkpoint 4! \n\n";cout.flush();}
#define defN 100001

//put smth supposed to be evaluated no matter what in an if only 
//for a comparison which changes another value, accidentally compared the comparison value with the value to be changed instead TwT
//set the value to be min/maxed to a value that IS the min/max D:
//you can't just push in the values into flarg and fmal randomly, they are fLARGE and fSMALL for a reason smh
//cases where flarg or fsmal are ampty: undefined beehaviour
//multiset.erase(smth) removes ALL occurences of that thing!! :00

vector<int>costs(defN);
vector<vector<int>>adjlist(defN);
vector<bool>visited(defN,false);
vector<vector<int>>children(defN);
multiset<int>flarg,fsmal;

void dfs(int cn)
{
	visited[cn]=true;
	for(int to:adjlist[cn])
	{
		if(visited[to])continue;
		children[cn].pb(to);
		dfs(to);
	}
}

int compy()
{
	/*cout<<"\n";
	for(auto x=flarg.begin();x!=flarg.end();x++)
	{
		cout<<*x<<" ";
	}
	cout<<"\n";
	for(auto x=fsmal.begin();x!=fsmal.end();x++)
	{
		cout<<*x<<" ";
	}
	cout<<"\n";*/
	if(flarg.size()==fsmal.size())
	{
		return((*flarg.begin()+*fsmal.rbegin())/2);
	}
	else
	{
		return(*flarg.begin());
	}
}

void reorder()
{
	if(fsmal.size()>flarg.size())
	{
		flarg.insert(*fsmal.rbegin());
		fsmal.erase(prev(fsmal.end()));
	}
	if(flarg.size()==(fsmal.size()+2))
	{
		fsmal.insert(*flarg.begin());
		flarg.erase(flarg.begin());
	}
}

int search(int cn,bool type)
{
	int cc=costs[cn],retval=(type?0:LLONG_MAX);
	if((!flarg.empty())&&cc<=(*flarg.begin()))
	{
		fsmal.insert(cc);
	}
	else
	{
		flarg.insert(cc);
	}
	reorder();
	for(int to:children[cn])
	{
		if(type)retval=max(retval,search(to,1-type));
		else retval=min(retval,search(to,1-type));
	}
	if(children[cn].empty())
	{
		int ans=compy();
		auto x=fsmal.find(cc);
		if(x!=fsmal.end())fsmal.erase(x);
		else flarg.erase(flarg.find(cc));
		reorder();
		return ans;
	}
	auto x=fsmal.find(cc);
	if(x!=fsmal.end())fsmal.erase(x);
	else flarg.erase(flarg.find(cc));
	reorder();
	return retval;
}
	
signed main()
{
    int t1,t2,t3,t4;
    //mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	int n;cin>>n;
	for(int a=1;a<=n;a++)
	{
		cin>>costs[a];
	}
	for(int a=1;a<n;a++)
	{
		cin>>t1>>t2;
		adjlist[t1].pb(t2);
		adjlist[t2].pb(t1);
	}
	
	dfs(1);
	int anss=search(1,1);
	cout<<anss;
}

//to obtain the median: -> keep 2 multisets then take front/end :D
//go down the list, then when you reach a leaf return the median -> remember to pop out your leaf number before leaving -> use sets for log(n) time complexity! :D
//at none leaf, push in your number than traverse into each of the children to get the possible medians
//with possible medians, if po then take largest else if not po then take smallest

//insert the number in the correct multiset
//then go reorder
