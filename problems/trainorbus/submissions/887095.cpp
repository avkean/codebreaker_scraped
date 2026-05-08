
#include <bits/stdc++.h>
using namespace std;

int main() {
	int n;
    cin >> n;

    vector<int> train(n),bus(n);

    for(int i=0;i<n;i++){
        cin >> train[i];
    } 

    for(int i=0;i<n;i++){
        cin >> bus[i];
    } 

    int total_time=0;

    for(int i=0;i<n;i++){
        total_time+=min(train[i],bus[i]);
    }

    cout << total_time;
}
