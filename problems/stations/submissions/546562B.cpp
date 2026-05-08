#include <bits/stdc++.h>
using namespace std;

#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int find_next_station(int s, int t, vector<int> c){
	sort(c.begin(), c.end());
	if (c.size()==1)return c[0];
	if (!s){
		for (int i=c.size()-1; i>=1; --i)if (t<=c[i]&&t>c[i-1])return c[i];
		return c[0];
	}
	if (s>c.back()){
		if (t<c[1]||t>s)return c[0];
		for (int i=1; i<c.size()-1; ++i)if (t>=c[i]&&t<c[i+1])return c[i];
		return c.back();
	}
	else{
		if (t<s||t>c[c.size()-2])return c.back();
		for (int i=c.size()-2; i>=1; --i)if (t<=c[i]&&t>c[i-1])return c[i];
		return c[0];
	}
}
