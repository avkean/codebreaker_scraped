#include <bits/stdc++.h>
using namespace std;

long long int N;

int main(){

    scanf(" %lld",&N);

    long long int num = N + 1;

    long long int num1 = (long long int)floor(sqrt(num * 2)) - 1;

    while( (num1 <= N && (num1 + 1) * (num1 + 2) / 2 <= num) || num1 < 0 ){
        num1++;
    }

    printf("%lld",N + 1 - num1);
}
