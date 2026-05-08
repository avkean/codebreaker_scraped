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
	int n, i=0, sum=0;
	string s, ans="";
	cin>>n>>s;
	vector<int> c(10, 0);
	for (int j=0, t=0; j<n; ++j)t=(t+s[j]-'0')%10, ++c[t];
	while (i<n){
		for (int j=9, temp; j>=0; --j)if (c[(sum+j)%10]){
			temp=(sum+j)%10;
			bool kill=0;
			while (sum!=temp||!kill){
				kill=1;
				sum=(sum+s[i]-'0')%10;
				--c[sum];
				++i;
			}
			ans+='0'+j;
			break;
		}
	}
	cout<<ans;
}
