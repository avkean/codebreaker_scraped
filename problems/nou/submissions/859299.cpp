#include<iostream>
using namespace std;
int main(){ios::sync_with_stdio(0);cin.tie(0);char c;long long a=0,b=0;while(cin>>c){if(c=='u'){a+=b*(b+1)/2;b=0;}else b++;}cout<<a+b*(b+1)/2;}