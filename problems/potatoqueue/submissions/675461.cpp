#include "potatoqueue.h"
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;
int head_id, next_id, height[MAXN], up[MAXN], st[MAXN], ssize = 0;
bool alive[MAXN];

void init(){
    head_id=1, next_id=1;
}

void join(int H){
    int id = next_id++;
    height[id] = H;
    alive[id] = true;

    while (ssize > 0) {
        int top_id = st[ssize - 1];
        if (!alive[top_id] || height[top_id] < H) {
            --ssize;
        } else break;
    }
    if (ssize==0) {
        up[id] = 0;
    } else {
        up[id] = st[ssize - 1];
    }
    st[ssize++] = id;
}

void serve(){
    int id = head_id;
    alive[id] = 0;
    ++head_id;
}

int findUp(int i) {
    int j = up[i];
    if (j==0) return 0;
    if (alive[j]) return j;

    int curr = j;
    while (curr != 0 && !alive[curr]) {
        curr = up[curr];
    }
    int k = curr;

    curr = j;
    while (curr != k) {
        int next = up[curr];
        up[curr] = k;
        curr = next;
    }
    up[i] = k;
	return k;
}

int query(int N){
    int p = findUp(head_id+N-1);
    if (p==0) return -1;
    return p-head_id;
}
