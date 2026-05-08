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
	int n, a;
	char c;
	vector<int> vect(2, 0);
	cin>>n>>vect[1];
	for (int i=2; i<=n; ++i){
		cin>>c>>a;
		if (c=='-')vect.pb(-a);
		else if (vect.back()>0)vect.back()+=a;
		else vect.pb(a);
	}
	vector<int> psum(vect.size(), 0);
	for (int i=1; i<vect.size(); ++i)psum[i]=psum[i-1]+vect[i];
	int ans=psum[vect.size()-1];
	for (int i=vect.size()-2, sum=0; i>=1; sum+=abs(vect[i+1]), --i)if (vect[i]<0)ans=max(ans, psum[i-1]+vect[i]-vect[i+1]+sum);
	cout<<ans;
}
