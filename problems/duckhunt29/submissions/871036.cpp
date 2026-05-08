#include "duckhunt29.h"

void finddist(int M, int N){
    int arr[N];
    for (int i = 0; i < N; i++) {
        int a = query(M);
        if (a == -1) arr[i] = 1;
        else arr[i] = -1;
    }
    //for (int i : arr) cerr << i << " "; cerr << endl;
    int low = 1, high = M;
    int q = 0;
    while (low <= high) {
        int mid = (low + high) / 2;
        //cerr << mid << endl;
        int a = query(mid);
        a *= arr[q % N];
        if (a == -1) high = mid - 1;
        else low = mid + 1;
        q++;
    }
}