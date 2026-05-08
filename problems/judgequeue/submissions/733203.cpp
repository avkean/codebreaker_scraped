#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000000 + 5;
static int prevv[MAXN], nextv[MAXN];
static bool in_list[MAXN];
static int head = 0, tail = 0;

void link_nodes(int left, int right) {
    if (left) nextv[left] = right;
    if (right) prevv[right] = left;
}

void init(int X, int N) {
    head = tail = 0;
    int lim = max(X, N);
    if (lim > MAXN - 1) lim = MAXN - 1;
    for (int i = 0; i <= lim; ++i) {
        prevv[i] = nextv[i] = 0;
        in_list[i] = false;
    }
}

void detach(int id) {
    if (id <= 0 || !in_list[id]) return;
    int p = prevv[id], n = nextv[id];
    if (p) nextv[p] = n; else head = n;
    if (n) prevv[n] = p; else tail = p;
    prevv[id] = nextv[id] = 0;
    in_list[id] = false;
}

void push_front(int id) {
    if (id <= 0) return;
    if (in_list[id]) detach(id);
    if (!head) {
        head = tail = id;
        prevv[id] = nextv[id] = 0;
    } else {
        link_nodes(id, head);
        prevv[id] = 0;
        head = id;
    }
    in_list[id] = true;
}

void push_back(int id) {
    if (id <= 0) return;
    if (in_list[id]) detach(id);
    if (!tail) {
        head = tail = id;
        prevv[id] = nextv[id] = 0;
    } else {
        link_nodes(tail, id);
        nextv[id] = 0;
        tail = id;
    }
    in_list[id] = true;
}

void insert_before(int id, int ref) {
    if (id <= 0) return;
    if (ref <= 0 || !in_list[ref]) {
        push_back(id);
        return;
    }
    if (in_list[id]) detach(id);
    if (ref == head) {
        push_front(id);
        return;
    }
    int p = prevv[ref];
    link_nodes(p, id);
    link_nodes(id, ref);
    in_list[id] = true;
}

void insert_after(int id, int ref) {
    if (id <= 0) return;
    if (ref <= 0 || !in_list[ref]) {
        push_back(id);
        return;
    }
    if (in_list[id]) detach(id);
    if (ref == tail) {
        push_back(id);
        return;
    }
    int n = nextv[ref];
    link_nodes(ref, id);
    link_nodes(id, n);
    in_list[id] = true;
}

int queue_front() { return head; }
int queue_back() { return tail; }
int sub_before(int ref) { return prevv[ref]; }
int sub_after(int ref) { return nextv[ref]; }

void pop_front() {
    if (!head) return;
    detach(head);
}

void pop_back() {
    if (!tail) return;
    detach(tail);
}

void erase(int id) {
    detach(id);
}


