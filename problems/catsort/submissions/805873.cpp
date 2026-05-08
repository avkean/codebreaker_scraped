#include <bits/stdc++.h>
#include <iostream>
using namespace std;
int main(){
	
	long long int n, t, current, previous=67, moves=0;
	cin >> n >> t;
 
    for (long long int i = 0; i < n; i++) {
        cin >> current;
        if (t == 0){
            //scramble
            if (previous == i or (i == (n-1) and current == i+1)){
                moves += 2;
            } else {
                previous = current;
            }
        } else {
            //sorted
            moves += abs(current - i - 1);
        }
    }
	
	cout << moves;
}