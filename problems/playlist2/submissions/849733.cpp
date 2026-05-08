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
#include <random>
#include <chrono>
#include <fstream> 
using namespace std;

#define int long long
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second
#define pb push_back

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, qq, a;
	string s;
	cin>>n>>qq;
	queue<int> q;
	while (qq--){
		cin>>s;
		if (s=="Push"){
			cin>>a;
			q.push(a);
			if (q.size()>n)q.pop();
		}
		else if (s=="Pop"&&q.size())q.pop();
		else if (s=="Play")cout<<(q.size()?q.front():-1)<<"\n";
	}
}