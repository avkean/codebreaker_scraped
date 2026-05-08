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

int dy[8]={1, 1, 2, 2, -2, -2, -1, -1};
int dx[8]={2, -2, 1, -1, 1, -1, 2, -2};

int knight(int a, int b){
	a=abs(a), b=abs(b);
	if (a>b)swap(a, b);
	if (2*a==b)return a;
	if (a==b){
		if (!(a%3))return 2*a/3;
		if (a%3==1)return 2+2*(a-1)/3;
		return 4+2*(a-2)/3;
	}
	if (!a){
		if (!(b%4))return b/2;
		if (b%4==2)return 2+(b-2)/2;
		return 3+(b-(b%4))/2;
	}
	if (2*a<b)return knight(0, b-2*a)+a;
	return knight(2*a-b, 2*a-b)+b-a;
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int q, a, b, c, d;
	string s;
	cin>>q;
	while (q--){
		int ans=LLONG_MAX/2;
		cin>>s>>a>>b>>c>>d;
		map<char, bool> got;
		for (auto e:s)got[e]=1;
		if (got['R']){
			if (a==c||b==d)ans=min(ans, 1ll);
			else ans=min(ans, 2ll);
		}
		if (got['P']&&b==d&&a<=c)ans=min(ans, c-a);
		if (got['K'])ans=min(ans, max(llabs(a-c), llabs(b-d)));
		if (got['Q']){
			if (a==c||b==d||llabs(a-c)==llabs(b-d))ans=min(ans, 1ll);
			else ans=min(ans, 2ll);
		}
		if (got['B']){
			if (llabs(a-c)==llabs(b-d))ans=min(ans, 1ll);
			else if (llabs(a-b)%2==llabs(c-d)%2)ans=min(ans, 2ll);
			else if (s.size()>1)ans=min(ans, 3ll);
			if (got['P']&&llabs(a-c)==llabs(b+1-d))ans=min(ans, 2ll);
			if (got['K'])for (int i=-1; i<=1; ++i)for (int j=-1; j<=1; ++j)if (llabs(a+i-c)==llabs(b+j-d))ans=min(ans, 2ll);
			if (got['N'])for (int i=0; i<8; ++i)if (llabs(a+dy[i]-c)==llabs(b+dx[i]-d))ans=min(ans, 2ll);
		}
		if (got['N']){
			ans=min(ans, knight(a-c, b-d));
			if (got['P'])ans=min(ans, 1+knight(a-c, b+1-d));
			if (got['K'])for (int i=-1; i<=1; ++i)for (int j=-1; j<=1; ++j)ans=min(ans, 1+knight(a+i-c, b+j-d));
			for (int i=0; i<8; ++i)ans=min(ans, 1+knight(a+dy[i]-c, b+dx[i]-d));
		}
		cout<<(ans==LLONG_MAX/2?-1:ans)<<"\n";
	}
}