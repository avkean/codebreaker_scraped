#include "Alice.h"
#include <bits/stdc++.h>
using namespace std;

#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

vector<pii> Alice(){
	vector<pii> res;
	long long x=setN(5000);
	for (int i=1; i<5000; ++i)res.pb(mp(x%i+1, i+1));
	return res;
}