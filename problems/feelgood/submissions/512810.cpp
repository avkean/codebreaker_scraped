#include <iostream>
#include <cmath>
#include <string>
#include <cstring>
#define int long long 
using namespace std;
string s;
int m = 1e9+7;
int arr[10];
int z(int a){
    int ans = 0;
    for (int i=0;i<a;i++){
        ans+=pow(10,i);
    }
    return a;
}
void dp(int i){
    int x = s[i] - '0';
    int n = s.size();
    if (i==n) return;
    for (int j=0;j<10;j++){
        arr[j]+= (long long)pow(10,n-i-2)*(n-i-1)*x;
        arr[j]%=m;
    }
    for (int j=0;j<x;j++){
        arr[j]+=(long long)pow(10,n-i-1);
        arr[j]%=m;
    }
    arr[0]= (-(long long)pow(10,n-i-1)+arr[0])%m;
    arr[x] += 1 +  stoll(s)% (long long)pow(10,n-i-1);
    arr[x]%=m;
    dp(i+1);
    

}
main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t=0;
    int a,b;
    cin>>a>>b;
    a--;
    int ans = 0;
    s = to_string(a);
    dp(0);
    s = to_string(b);
    for (int i=0;i<10;i++){
        arr[i]=-arr[i];

    }
    dp(0);
    
    for (int i=0;i<10;i++){
        cout << (arr[i]%m+m)%m << ' ';
    }
}