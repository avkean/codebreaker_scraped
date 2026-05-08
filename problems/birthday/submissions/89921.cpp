#include <iostream>
#include <cmath>
using namespace std;
long long m = 1e9 + 7;
long long fact[200005];
long long inv_fact[200005];
long long prefix[100005];
long long exponentiate(long long a, long long n){
    long long res = 1;
    while (n>0){
        if (n%2==1) res = (res*a)%m;
        n/=2;
        a = (a*a) %m;
    }
    return res%m;
}
long long modInverse(long long n){
    return exponentiate(n,m-2)%m;

}
long long nCr(long long n, long long r){
    if (n<r) return 0;
    //cout  << fact[n] << ' ' << inv_fact[r] << ' ' << inv_fact[n-r] <<'\n';
    return ((fact[n]*inv_fact[r])%m*inv_fact[n-r])%m;


}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    long long c,d,q;
    cin>>c>>d>>q;
    long long a,b;
    fact[0] = 1;
    for (int i=1;i<200005;i++){
        fact[i] = (fact[i-1] * i) %m;
    }
    inv_fact[200004] = modInverse(fact[200004]);
    for (int i=200004;i>0;i--){
        inv_fact[i-1] = (inv_fact[i] * i) %m;
    }
    //prefix sum 
    prefix[0] = exponentiate(2,c);
    for (int i=1;i<=100004;i++){
        prefix[i] = (2 * prefix[i-1] - nCr(i+c-1,c) + m)%m;
    }
    while (q--){
        cin>>a>>b;
        if (a==1){
            cout << prefix[b-c] << '\n';
        }
        else{
            cout << nCr(d+1,b+1) <<'\n';;
        }
    }
}