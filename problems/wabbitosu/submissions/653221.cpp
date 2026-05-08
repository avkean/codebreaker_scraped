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

//have to end off with a push curr into nummys : or else if it ends with a string of same numbers then it won't get pushed :(
//character to integer issue (if you do (int)character then you get its ascii D:)
signed main()
{
    int t1,t2,t3,t4;
    //mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	int n;cin>>n;
	
	int prev=-1,curr=0;
	vector<vector<pii>>nummys(n+1);
	string s;cin>>s;
	for(int a=0;a<n;a++)
	{
		t1=s[a]=='0'?0:1;
		//debu2(t1,prev);
		if(t1!=prev){nummys[curr].pb(mp(curr,1));curr=1;}
		else{curr++;}
		prev=t1;
	}

	nummys[curr].pb(mp(curr,1));
	
	int ca=n;
	for(int a=0;a<=2*n;a++)
	{
		while(ca!=1&&nummys[ca].empty())
		{
			ca--;
		}
		
		//debu2(nummys[ca].empty(),(*(nummys[ca].rbegin())).ff);
		pii cc=*(nummys[ca].rbegin());
		nummys[ca].pop_back();
		//debu2(ca,ceil((double)cc.ff/(double)(cc.ss+1)));
		nummys[ceil((double)cc.ff/(double)(cc.ss+1))].pb(mp(cc.ff,cc.ss+1));
		if(a!=0&&a%2==0)cout<<ca<<" ";
	}
}


