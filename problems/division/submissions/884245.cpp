#include<bits/stdc++.h>
using namespace std;
int main()
{
	int n;
	cin >> n;
	if (1900<=n)
		cout << "Division 1";
	if (1600<=n&&n<=1899)
		cout << "Division 2";
	if (1400<=n&&n<=1599)
		cout << "Division 3";
	if (n<=1399)
		cout << "Division 4";
}