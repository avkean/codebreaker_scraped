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

vector<int> dsu;

int fp(int a){
	if (dsu[a]==-1)return a;
	return dsu[a]=fp(dsu[a]);
}

void merge(int a, int b){
	a=fp(a), b=fp(b);
	if (a==b)return;
	dsu[a]=b;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, e, q, a, b;
	cin>>n>>e>>q;
	dsu.resize(2*n, -1);
	while (e--){
		cin>>a>>b;
		merge(a, b+n);
		merge(a+n, b);
	}
	while (q--){
		cin>>a>>b;
		if (fp(a)==fp(b)&&fp(a)==fp(b+n))cout<<"both\n";
		else if (fp(a)==fp(b))cout<<"even\n";
		else if (fp(a)==fp(b+n))cout<<"odd\n";
		else cout<<"none\n";
	}
}
