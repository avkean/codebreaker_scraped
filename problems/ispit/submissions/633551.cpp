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
#include <cassert>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, k;
	cin>>n>>k;
	vector<string> vect(n);
	for (int i=0; i<n; ++i)cin>>vect[i];
	for (int i=0; i<n-k+1; ++i){
		vector<string> temp=vect;
		unordered_map<string, bool> m;
		for (int j=0; j<n; ++j){
			sort(temp[j].begin()+i, temp[j].begin()+i+k);
			if (m[temp[j]]){
				cout<<"DA";
				return 0;
			}
			m[temp[j]]=1;
		}
	}
	cout<<"NE";
}