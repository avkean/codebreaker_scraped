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

int n, vect[505], dp[505][505];

int stamp(int start, int end){
	if (start>end)return 0;
	if (dp[start][end]!=-1)return dp[start][end];
	int res=INT_MAX;
	for (int i=start; i<=end; ++i){
		if (start&&vect[start-1]==vect[i])res=min(res, stamp(start+1, i)+stamp(i+1, end)+1);
		else res=min(res, stamp(start+1, i)+stamp(i+1, end)+3);
	}
	dp[start][end]=res;
	return dp[start][end];
}

int main(){
	cin>>n;
	for (int i=0; i<n; ++i)cin>>vect[i];
	memset(dp, -1, sizeof(dp));
	cout<<stamp(0, n-1);
}
