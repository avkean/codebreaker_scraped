#include "stagegames_part2.h"
#include <algorithm>
using namespace std;

// Prepare an array. zero -> index of 1, one -> index of 2, large -> index of N
void prepareArray(int* arr, int zero, int one, int large, int N) {
    int counter = 3;
    for (int i=0;i<N;i++) {
        if (i != zero && i != one && i != large) {
            arr[i] = counter++;
        }
    }
    arr[zero] = 1;
    arr[one] = 2;
    arr[large] = N;
}

void play2(int N) {
    int Q[510];
    int result[510];
    result[0] = 1;
    if (N == 1) return; // done
    prepareArray(Q, 0, 2, 1, N);
    int Q1 = ask2(Q);
    prepareArray(Q, 1, 2, 0, N);
    int Q2 = ask2(Q);
    result[1] = (Q2-Q1)/2+result[0];
    int m = min(result[0], result[1]);
    int nonZero = result[0]<result[1]?1:0;
    for (int i=2;i<N;i+=2) {
        if (i == N-1) {
            // N is odd case
            prepareArray(Q, N-2, 0, N-1, N);
            int Q1 = ask2(Q);
            prepareArray(Q, N-1, 0, N-2, N);
            int Q2 = ask2(Q);
            result[N-1] = result[N-2] + (Q2-Q1)/2;
            m = min(m, result[N-1]);
            break;
        }
        prepareArray(Q, i, nonZero, i+1, N);
        int Q1 = ask2(Q); // P[i]-1+N-P[i+1]
        Q[i] = N, Q[i+1] = 1;
        int Q2 = ask2(Q); // P[i+1]-1+N-P[i]
        int diff = (Q1-Q2)/2;
        // diff = 2*(P[i]-P[i+1])/2 = P[i] - P[i+1]
        if (diff > 0) {
            // P[i] > 0
            prepareArray(Q, i+1, i, nonZero, N); // compare with Q2
            int Q3 = ask2(Q);
            result[i] = result[nonZero] + (Q3-Q2)/2;
            result[i+1] = result[i] - diff;
        } else {
            // P[i+1] > 0
            prepareArray(Q, i, i+1, nonZero, N); // compare with Q1
            int Q3 = ask2(Q);
            result[i+1] = result[nonZero] + (Q3-Q1)/2;
            result[i] = result[i+1] + diff;
        }
        m = min(m, result[i]);
        m = min(m, result[i+1]);
    }
    m--;
    for (int i=0;i<N;i++) result[i] -= m;
    answer(result);
}