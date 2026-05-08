#include<bits/stdc++.h>
using namespace std;

int n;
pair<int,int>ab[200005];
#define f first
#define s second

int main(){
  cin >> n;
  for(int i =0;i<n;i++){ 
    cin >> ab[i].f >> ab[i].s;
  }
  sort(ab,ab+n);
  int c = ab[0].s;
  for(int i = 0;i<n;i++){
    if(ab[i].s>=c){
      c = ab[i].s;
    }
    else{
      c = ab[i].f;
    }
  }
  cout << c;
}