#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main()
{
	int n;
	cin >> n;
	
	map<int, priority_queue<int, vector<int>, greater<>>> m;
	
	for (int i = 0; i<n; ++i)
	{
	  int a, b;
	  
		cin >> a >> b;
		m[a].push(b);
	}
	
	
	int i = 0;
	int cost = 0;
	while (true)
	{
		if (i-1==m.rbegin()->first) break;
		auto &ms = m[i];
		
		while (ms.size()>1)
		{
		  int a = ms.top();
		  ms.pop();
		  int b = ms.top();
		  ms.pop();
			m[i+1].push(a+b);
			cost+=a+b;
		}
		++i;
	}
	cout << cost;
}