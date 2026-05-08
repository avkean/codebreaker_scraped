#include "judgequeue.h"
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;  // maximum N (submission IDs up to 1e6)

int prevID[MAXN], nextID[MAXN];
int head, tail;

/* Initialize */
void init(int X, int N) {
    for (int i = 1; i <= N; i++) {
        prevID[i] = nextID[i] = 0; // 0 = "not linked"
    }
    head = tail = 0; // queue is empty
}

/* Insert functions */
void push_front(int subID) {
    prevID[subID] = 0;
    nextID[subID] = head;
    if (head) prevID[head] = subID;
    head = subID;
    if (!tail) tail = subID;
}

void push_back(int subID) {
    nextID[subID] = 0;
    prevID[subID] = tail;
    if (tail) nextID[tail] = subID;
    tail = subID;
    if (!head) head = subID;
}

void insert_before(int subID, int ref) {
    int p = prevID[ref];
    prevID[subID] = p;
    nextID[subID] = ref;
    prevID[ref] = subID;
    if (p) nextID[p] = subID;
    else head = subID;
}

void insert_after(int subID, int ref) {
    int n = nextID[ref];
    nextID[subID] = n;
    prevID[subID] = ref;
    nextID[ref] = subID;
    if (n) prevID[n] = subID;
    else tail = subID;
}

/* Access functions */
int queue_front() { return head; }
int queue_back() { return tail; }
int sub_before(int ref) { return prevID[ref]; }
int sub_after(int ref) { return nextID[ref]; }

/* Remove functions */
void pop_front() {
    int subID = head;
    head = nextID[head];
    if (head) prevID[head] = 0;
    else tail = 0;
    prevID[subID] = nextID[subID] = 0;
}

void pop_back() {
    int subID = tail;
    tail = prevID[tail];
    if (tail) nextID[tail] = 0;
    else head = 0;
    prevID[subID] = nextID[subID] = 0;
}

void erase(int subID) {
    int p = prevID[subID], n = nextID[subID];
    if (p) nextID[p] = n;
    else head = n;
    if (n) prevID[n] = p;
    else tail = p;
    prevID[subID] = nextID[subID] = 0;
}
