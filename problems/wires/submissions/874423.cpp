#include "wires.h"
#include <bits/stdc++.h>
using namespace std;

void wire(int n, int P, int order[]) {
    int v = 1;
    int h = 1;
    int idx = 0;

    while (v <= n && h <= n) {
        if (press(v, h) == 1) {
            order[idx++] = 0;
            v++;
        } else {
            order[idx++] = 1;
            h++;
        }
    }

    while (v <= n) {
        order[idx++] = 0;
        v++;
    }
    while (h <= n) {
        order[idx++] = 1;
        h++;
    }
	order[2*n] = -1;
	return;
}	