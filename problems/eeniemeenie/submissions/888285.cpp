#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a,c;
    string in;
    cin >> a >> c;
    vector<string> b;
    for (long long i = 0; i < a;  i++){
        cin >> in;
        b.push_back(in);
    }
	if (a == 2){
		cout << b[c%2];
	} else {
    cout << b[c%a];
	}
    
    return 0;
}