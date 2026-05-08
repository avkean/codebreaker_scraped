#include<bits/stdc++.h>
using namespace std;
const int maxn = 300005;
int n,q,k;
int ans[maxn];
long long ps[maxn];
int p[maxn];
int x[maxn];

int main(){

	
	//input
	cin >> n >> q >> k;
	for(int i = 1;i<=n;i++)cin >> p[i];
	for(int i = 1;i<=q;i++)cin >> x[i];
	sort(p+1,p+n+1,greater<int>());
	//build prefix sum
	for(int i = 1;i<=n;i++){
		ps[i]+= p[i];
        ps[i] += ps[i-1];
    }
    
	

	for(int i = 1;i<=q;i++){
		int lol = x[i] / (k + 1);
		cout << ps[x[i]] + ps[lol] << "\n";
	}
	
}
