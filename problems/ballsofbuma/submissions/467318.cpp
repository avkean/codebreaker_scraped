#include <cstdio>
#include <stdio.h>
#include <stdbool.h>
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

int32_t main(){
	string s;
	cin>>s;
	vector<pair<char, int> > vect;
	for (int i=0; i<s.size(); ++i){
		if (!i||s[i]!=s[i-1])vect.pb(mp(s[i], 1));
		else ++vect.back().se;
	}
	if (!(vect.size()%2)||vect[vect.size()/2].se==1){cout<<0;return 0;}
	for (int i=0; i<vect.size()/2; ++i)if (vect[i].fi!=vect[vect.size()-i-1].fi||vect[i].se+vect[vect.size()-i-1].se<3){cout<<0;return 0;}
	cout<<vect[vect.size()/2].se+1;
}
