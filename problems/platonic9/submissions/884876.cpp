// Source: https://usaco.guide/general/io

#include <bits/stdc++.h>
using namespace std;

int main() {
	int n,k;
    cin >> n >>k; 
    vector<int> v(n);
    for (int i=0;i<n;i++){
        cin >> v[i];
    }

    if(k%2==1){
        reverse(v.begin(),v.end());
    } 

     for (int i=0;i<n;i++){
        cout << v[i]<<" ";
    }
}
