#include <bits/stdc++.h>
#define int long long
using namespace std;

int32_t main() {
    int n, x=0, y=0; cin>>n;
    for(int i=0; i<n; i++){
        string s; int a; cin>>s>>a;
        if(s == "UP"){
            y+=a;
        }
        else if(s == "DOWN"){
            y-=a;
        }
        else if(s == "LEFT"){
            x-=a;
        }
        else{
            x+=a;
        }
    }
    cout<<x<<' '<<y;
    }