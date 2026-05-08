/*
using induction we can prove that any single even pile is possible,
and any single odd pile is impossible

note that a single pile can be split into any combination of piles
which sum up to its value

note that a+b and a XOR b have the same parity

with this, the solution is obvious
*/
#include <iostream>
using namespace std;

#define ll long long

int main() 
{
    //FINE I'LL REIMPLEMENT IN C++
    ll n; cin>>n;
    ll s=0;
    for (ll i=0;i<n;i++){
      ll v; cin>>v;
      s=(s+v)%2;
    }
    if (s==0){
      cout<<"Yes";
    }else{
      cout<<"No";
    }
}