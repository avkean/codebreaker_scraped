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
	cerr<<"\n";\
}
#define c1 {cerr << "Checkpoint 1! \n\n";cerr.flush();}
#define c2 {cerr << "Checkpoint 2! \n\n";cerr.flush();}
#define c3 {cerr << "Checkpoint 3! \n\n";cerr.flush();}
#define c4 {cerr << "Checkpoint 4! \n\n";cerr.flush();}
#define moddy 998244353

signed main()
{
    int t1,t2,t3,t4;
    //mt19937_64 rnd(chrono::high_resolution_clock::now().time_since_epoch().count());
    //ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	
	int n,k;cin>>n>>k;
	vector<vector<int>>dp(n+1,vector<int>(n+1,0));
	
	dp[0][0]=1;	
	for(int a=1;a<=n;a++) //the number of things you can take 
	{
		dp[a][a]=1;
		for(int b=a-1;b>=1;b--) //the sum you can take relative to what you have
		{
			dp[a][b]=(b*2>a?0:dp[a][b*2])+dp[a-1][b-1];
			dp[a][b]%=moddy;
		}
	}
	
	cout<<dp[n][k];
}	


//what matters is the sum RELATIVE TO the number of fractions you can afford to do
//-> realise that it actually doesn't matter which level you're on!
//-> bc what matters is the number of ways to decompose a single full thing into smaller things n times

//-> is a bit like that one other question
//so why is the answer not infinite? where does the tree root have to end?
//-> at 1/n at the most : because when n is larger than that, you cannot possibly have enough parts to build up to k

//-> in essence, your number of parts never changes -> is the constant that truly matters
//keep going down until you reach the base case where you have n parts left and need exactly a sum of n! :D -> could happen at any point in time?? -> sure ig
//-> so what matters is the relative distance between sum and number of parts

//-> when the difference is 0 the answer is fixed 1
//-> when the different is negative the answer is 0 : there is no fixed way
//-> when the difference is 1 : you can have 1 split operation -> does it matter what you split? yes ofc
//-> the difference is 1?? -> how many ways can you split??
//-> go loop down to others : -> is basically [n+1][n] 
//-> [n+1][n] -> becomes [n][n-1] + [n+1][2*n]
//in essence what you already have does not matter
//basically you want to build a sum of n with n+1 parts : going from the bottom-up

//-> what matters is solely the difference??
//-> then can't we do a difference dp?
//but will loop down: difference of 1 -> difference of 1 then for each one just branch off to difference of ...? 
//-> number of times I can loop downwards : 1 I can only split my thing into 2 once
//-> but it matters because rather than just splitting upwards youu can also join upwards and then go split the below ones
//-> i.e. it is a sum of:
//=> [n-1][k-1] and ...


//going back to the official solution:
//-> in essence you do : n-1, k-1 and n, 2*k
//-> then how??? -> go -> 
