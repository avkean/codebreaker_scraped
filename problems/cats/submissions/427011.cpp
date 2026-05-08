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
#include <iostream>
#include <unordered_map>
#include <cmath>
#include <cctype>
#include <bitset>
#include <iomanip>
#include <cstring>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int32_t main(){
	int t, x, l, n;
	cin>>t;
	while (t--){
		cin>>x>>l>>n;
		int k=l/(2*n)+1;
		cout<<2*n*k+__builtin_popcountll(k+1<60?(x-1)%(1ll<<(k+1)):x-1)%2<<"\n";
	}
}