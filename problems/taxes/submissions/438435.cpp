#include <iostream>
#include <map>
#include <vector>
#include <climits>
#include <stack>
#include <string>
#include <queue>
#include <algorithm>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <cmath>
#include <cctype>
#include <bitset>
#include <iomanip>
#include <cstring>
#include <numeric>
using namespace std;

#define int long long
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

const int BLK=270;

struct convex{
	deque <pii> cht;
	vector<pair<pii, int> > vect;

	int eval(pii line, int x){
		return line.first*x+line.second;
	}

	int query(int x){
		if (cht.empty())return 0;
		while (cht.size()>1){
			if (eval(cht[0], x)<eval(cht[1], x))cht.pop_front();//for min change the less than to more than
			else break;
		}
		return eval(cht[0], x);
	}

	long double intersect(pii a, pii b){
		return (long double)(b.second-a.second)/(a.first-b.first);
	}

	void insert(int m, int c){
		pii line = mp(m, c);
		while (!cht.empty()&&cht.back().first==m){
			if (cht.back().second<c)cht.pop_back();//for min change the less than to more than
			else return;
		}
		while (cht.size()>1){
			int s = cht.size();
			if (intersect(cht[s-1], line)<=intersect(cht[s-2], line))cht.pop_back();
			else break;
		}
		cht.push_back(line);
	}
	
	void update(int val){
		cht.clear();
		int i=0, sum=1;
		for (;i<vect.size()&&vect[i].fi.fi<val; ++i)vect[i].fi.se+=vect[i].fi.fi;
		if (i==vect.size()||vect[i].fi.fi!=val){
			for (int j=i; j<vect.size(); ++j)sum+=vect[j].se;
			vect.insert(vect.begin()+i, mp(mp(val, val*sum), 1));
		}
		else vect[i].fi.se+=vect[i].fi.fi, ++vect[i].se;
		for (auto a:vect)insert(a.fi.fi, a.fi.se);
	}
};

int32_t main(){
	int n, ans=0, m;
	cin>>n;
	vector<int> temp;
	vector<pii> vect(n);
	for (int i=0; i<n; ++i)cin>>vect[i].fi>>vect[i].se, temp.pb(vect[i].se);
	sort(temp.begin(), temp.end());
	temp.erase(unique(temp.begin(), temp.end()), temp.end());
	sort(vect.begin(), vect.end());
	m=(temp.size()-1)/BLK+1;
	vector<convex> hulls(m);
	vector<int> add(m, 0);
	for (int i=0; i<=n; ++i){
		for (int j=0; j<m; ++j)ans=max(ans, vect[i].fi*(n-i)+hulls[j].query(add[j]));
		if (i==n)break;
		int id=((lower_bound(temp.begin(), temp.end(), vect[i].se)-temp.begin()))/BLK;
		for (int j=0; j<id; ++j)++add[j];
		hulls[id].update(vect[i].se);
	}
	cout<<ans;
}
