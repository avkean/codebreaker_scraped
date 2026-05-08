#include <bits/stdc++.h>
using namespace std;
 
#define int signed int
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

map<string, int> dj;

void pannawit_supanwasa_is_gay_and_has_a_small_penis(){
	string start = "0123456789";
	dj[start]=0;
	queue<string> q;
	q.push(start);
	while (q.size()){
		string c=q.front();
		q.pop();
		if (dj[c]==6)return;
		int cc=dj[c]+1;
		for (int i=2; i<=c.size(); ++i){
			string temp=c;
			reverse(temp.begin(), temp.begin()+i);
			if (!dj.count(temp)){
				dj[temp]=cc;
				q.push(temp);
			}
		}
	}
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	pannawit_supanwasa_is_gay_and_has_a_small_penis();
	int t;
	cin>>t;
	while (t--){
		int n;
		cin>>n;
		basic_string<int> vect, temp;
		vect.resize(n), temp.resize(n);
		string s = "0123456789";
		for (int i=n-1; i>=0; --i)cin>>vect[i], temp[i]=vect[i];
		sort(temp.begin(), temp.end());
		for (int i=0; i<n; ++i)s[i]=48+lower_bound(temp.begin(), temp.end(), vect[i])-temp.begin();
		if (dj.count(s))cout<<dj[s]<<"\n";
		else{
			map<string, bool> vis;
			queue<pair<string, int> > q;
			q.push(mp(s, 0));
			while (q.size()){
				string c = q.front().fi;
				int a=q.front().se;
				q.pop();
				vis[c]=1;
				bool kill=0;
				for (int i=2; i<=c.size(); ++i){
					string temp=c;
					reverse(temp.begin(), temp.begin()+i);
					if (dj.count(temp)){
						cout<<a+7<<"\n";
						kill=1;
						break;
					}
					else if (!vis[temp])q.push(mp(temp, a+1));
				}
				if (kill)break;
			}
		}
	}
}
