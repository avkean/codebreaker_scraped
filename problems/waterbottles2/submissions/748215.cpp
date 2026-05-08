#include <bits/stdc++.h>
using namespace std;
#define ull unsigned long long

int main(){
	int n, k;
	ull s;
	cin >> n >> s >> k;
	for (int i = 0; i < k-1; ++i) cout << 0 << " ";
	int num = n-k+1;
	for (int i = k-1; i < n-1; ++i) cout << s/num << " ";
	cout << s/num + s%num << "\n";
}