#include<bits/stdc++.h>
using namespace std;
const int lbb = 1e5+5;
int n,q;
int a[lbb];
long long reverseps[lbb];
long long ps[lbb];
long long diff[lbb];
int one,two;

int main(){
	ios::sync_with_stdio(false),cin.tie(0);
    cin >> n >> q;
    for(int i = 1;i<n+1;i++){
        cin >> a[i];
        if(a[i]-a[i-1]<0){
          diff[i] = a[i]-a[i-1];
        }
        
    }
    for(int i = 1;i<n+1;i++){
        ps[i] += diff[i];
        ps[i] += ps[i-1];
        diff[i] = 0;
    }
    for(int i = n;i>0;i--){
        if((a[i]-a[i-1])>0){
          diff[n-i+1] = -(a[i]-a[i-1]);
        }
    }
    for(int i = 1;i<n;i++){
        reverseps[i] += diff[i];
        reverseps[i] += reverseps[i-1];
        
    }
    for(int i = 1;i<n;i++){
        reverseps[i] = abs(reverseps[i]);
    }
    for(int i =1;i<q+1;i++){
        cin >> one >> two;
        if(two > one){
          cout << abs(ps[two] - ps[one]) << endl;
        }
        else{
          cout << abs(reverseps[n-two] - reverseps[n-one]) << endl;
        }
    }
}
