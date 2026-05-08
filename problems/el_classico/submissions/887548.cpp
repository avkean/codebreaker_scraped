#include <bits/stdc++.h>
#define int long long
using namespace std;

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int a;
    cin>>a;
    if (a<=1) {
        cout<<"Hello World!";
    } else if(a==2) {
     cout<<"Bye Bye World!";   
    } else if (a%7==0 or a%11==0) {
        cout<<"Seven Eleven";
    } else {
        cout<<"skibidi";
    }
}