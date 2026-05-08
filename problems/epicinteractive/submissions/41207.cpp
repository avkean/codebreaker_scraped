//雪花飄飄北風嘯嘯
//天地一片蒼茫

#include "epicinteractive.h"

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/rope>
using namespace std;
using namespace __gnu_pbds;
using namespace __gnu_cxx;
#define ll long long
#define ii pair<ll,ll>
#define iii pair<ii,ll>
#define fi first
#define se second
#define debug(x) cout << #x << " is " << x << endl

#define pub push_back
#define pob pop_back
#define puf push_front
#define pof pop_front
#define lb lower_bound
#define up upper_bound

#define rep(x,start,end) for(auto x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()

#define indexed_set tree<ll,null_type,less<ll>,rb_tree_tag,tree_order_statistics_node_update>
//change less to less_equal for non distinct pbds, but erase will bug

mt19937 rng(177013);

vector<int> guess(int n){
	int backtrack=n;
	rep(x,1,n+1){
		if (x<10) backtrack+=1;
		else if (x<100) backtrack+=2;
		else if (x<1000) backtrack+=3;
		else if (x<10000) backtrack+=4;
		else backtrack+=5;
	}
	
	cin.seekg(-backtrack,ios_base::cur);
	
	int t;
	vector<int> v;
	rep(x,0,n){
		cin>>t;
		v.pub(t);
	}
	
	return v;
}
