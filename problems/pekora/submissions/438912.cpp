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
#include <nmmintrin.h>
using namespace std;

#define int long long
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

int32_t main(){
	int t;
	cin>>t;
	while(t--){
		int n, a, ans=0;
		cin>>n;
		vector<int> c(n+1, 0);
		for (int i=0; i<n; ++i){
			cin>>a;
			ans+=max(a-c[i], 0ll);
			c[i+1]+=max(c[i]-a, 0ll)+1;
			for (int j=2; j<=min(a, n-1-i); ++j)++c[i+j];
		}
		cout<<ans-1<<"\n";
	}
}
