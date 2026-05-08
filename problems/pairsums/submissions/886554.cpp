#include <bits/stdc++.h>
using namespace std;

int main(){
    long long N, odd = 0, even = 0, num;
    cin >> N;
    for (int i = 0; i < N; i++){
        cin >> num;
        if ((num % 2) == 0) even += 1; else if ((num % 2) == 1) odd += 1;
    }
    cout << (odd * even);

}
