#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main(){
    int N;
    cin >> N;
    int arr[N];
    for(int i=0; i<N; i++){
        cin >> arr[i];
    }
    sort(arr, arr+N);
    reverse(arr, arr+N);
	for(int i=0; i<N; i++){
        cout << arr[i] << " ";
    }
    return 0;
}