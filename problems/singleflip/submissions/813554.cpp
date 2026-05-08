#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    vector<int> A(N), B(N);
    for(int i = 0; i < N; i++) cin >> A[i];
    for(int i = 0; i < N; i++) cin >> B[i];
    int cnt = 0;
    for(int x = 0; x < N; x++) {
        if(A[x] == B[x]) cnt++;
    }
    cout << cnt << endl;
}
