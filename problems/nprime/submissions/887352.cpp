#include <bits/stdc++.h>
using namespace std;

int main(){
    long long n, primex2 = 0, answer;
    cin >> n;
    vector<string> numbers(120001, "true");
    
    for(int i = 2; i < 347; i++){
        if (numbers[i] == "true") for(int j = i*i; j < 120001; j += i) numbers[j] = "false";
    }

    for(int i = 2; i < 120001; i++){
        if (numbers[i] == "true") {
            primex2 += 1;
            if (primex2 == n) {
                answer = i;
                break;
            }
        }
    }
    cout << answer;
}