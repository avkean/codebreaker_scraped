#include <bits/stdc++.h>
using namespace std;
// look at x and y separately 
int main() {
	int n;
    cin >> n;

    vector<int> xs(n),ys(n);

    for (int i=0;i<n;i++){
        cin >> xs[i] >> ys[i];
    } 

    sort(xs.begin(),xs.end());
    sort(ys.begin(),ys.end()); 

    //take median of the numbers,if even no. just take any no between the middlevalues

    int x=xs[n/2];
    int y=ys[n/2];

    cout << x << " " << y <<endl;
    
}
