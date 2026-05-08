#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main() {
	int n,k; cin>>n>>k;
	if(n == 2){
		if(k == 1){
			cout << "YES" << endl;
			cout << '#' << '.' << endl << '.' << '.';
			return 0;
		}
		if(k == 0){
			cout << "YES" << endl;
			cout << '.' << '.' << endl << '.' << '.';
			return 0;
		}
		cout << "NO";
		return 0;
	}
	if(k <= (n*n)-n){
		cout << "YES" << endl;
		int fillCount = 0;
		int noFill = 0;
		if(n % 2 != 0){
			for (int i = 0; i < n; i++)
			{
				for (int j = 0; j < n; j++)
				{
					if(j == noFill){
						cout << '.';
						continue;
					}
					if(fillCount < k){
						cout << '#';
						fillCount++;
					}
					else{
						cout << '.';
					}
				}
				cout << endl;
				noFill++;
			}
		}
		else{
			noFill = n-1;
			for (int i = 0; i < n; i++)
			{
				if(i == n-1){
					noFill = 0;
				}
				for (int j = 0; j < n; j++)
				{
					if(j == noFill){
						cout << '.';
						continue;
					}
					if(fillCount < k){
						cout << '#';
						fillCount++;
					}
					else{
						cout << '.';
					}
				}
				cout << endl;
				if(i == 0){
					noFill = 0;
				}
				noFill++;
			}
		}
		
	}
	else{
		cout << "NO";
	}
}
