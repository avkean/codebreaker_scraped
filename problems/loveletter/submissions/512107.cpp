#include <bits/stdc++.h>
using namespace std;

#define int long long 
#define ld long double
#define show(x,y) cout << y << " " << #x << endl;
#define show2(x,y,i,j) cout << y << " " << #x << "  " << j << " " << #i << endl;
#define show3(x,y,i,j,p,q) cout << y << " " << #x << "  " << j << " " << #i << "  " << q << " " << #p << endl;
#define show4(x,y) for(auto it:y) cout << it << " "; cout << #x << endl;
typedef pair<int,int>pii;
typedef array<int,4>pi2;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
#define ll __int128

unordered_set<int>se;
int n,k;

void solve(){
	cin >> n >> k;
	k--;
	string s;
	cin >> s;
	unordered_set<char>se;
	for(int x=0;x<n;x++){
		se.insert(s[x]);
	}
	
	int arr[n];
	memset(arr,-1,sizeof(arr));
	int sz=se.size();
	for(int x=0;x<sz;x++){
		ll take=26-x-1;
		ll val=1;
		for(int y=x+1;y<sz;y++){
			val=(val*take);
			take--;
			val=min(val,(ll)k+1);
		}
		ll multi=k/val;
		arr[x]=multi;
		k%=val;
	}
	
	unordered_map<char,int>mp;
	unordered_set<int>take;
	int ptr=0;
	for(int x=0;x<n;x++){
		if(mp.find(s[x])!=mp.end()){
			char hold=mp[s[x]]+'a';
			cout << hold;
		}
		else{
			for(int y=0;y<26;y++){
				if(take.find(y)!=take.end()) continue;
				if(arr[ptr]==0){
					take.insert(y);
					mp[s[x]]=y;
					break;
				}
				arr[ptr]--;
			}
			ptr++;
			char hold=mp[s[x]]+'a';
			cout << hold;
		}
	}
}

int32_t main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	//cin >> t;
	//freopen("in.txt","r",stdin);
	while(t--){
		solve();
	}
}
