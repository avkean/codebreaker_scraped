#include <bits/stdc++.h>
using namespace std;
#define mp make_pair
#define pb push_back
#define f first
#define s second
#define ld long double
#define sz(x) static_cast<int>((x).size())
#define i5 tuple<int,int,int,int,int>
#define all(x) x.begin(), x.end()
#define iii tuple<int,int,int>
#define eb emplace_back
#define mt make_tuple
#define pll pair<int,int>
#define int long long
signed main(){
	int n,h;cin>>n>>h;
	vector<int> v(n);
	for(int i=0;i<n;i++)cin>>v[i];
	priority_queue<int> a;
	priority_queue<int,vector<int>,greater<int>> b;
	int ao=0, bo=0, y=0;
	a.push(v[0]);
	b.push(v[0]);
	for(int i=1;i<n;i++){
		ao -= h;
		bo += h;
		if(v[i] >= a.top() + ao and v[i] <= b.top() + bo){
			a.push(v[i] - ao);
			b.push(v[i] - bo);
		}
		else if(v[i] < a.top() + ao){
			y += a.top() + ao - v[i];
			b.push(a.top() + ao - bo);
			a.pop();
			a.push(v[i] - ao);
			a.push(v[i] - ao);
		}
		else {
			y += v[i] - (b.top() + bo);
			a.push(b.top() + bo - ao);
			b.pop();
			b.push(v[i] - bo);
			b.push(v[i] - bo);
		}
	}
	cout<<y;
}
