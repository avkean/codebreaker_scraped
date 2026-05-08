#include "wires.h"
#include <bits/stdc++.h>

void wire(int N, int P, int order[]){
	int idx = 0;
	int x = 1, y = 1;
	while(x <= N && y <= N){
		if(press(x, y)) x++, order[idx++] = 0;
		else y++, order[idx++] = 1;
	}
	while(x <= N) order[idx++] = 0, x++;
	while(y <= N) order[idx++] = 1, y++;
}