#include <bits/stdc++.h>
using namespace std;

vector<int> q;
vector<int> larger;
stack<pair<int,int>> s;
int i;
int start;
void init() {
    i = 0;
    start = 0;
}

void join(int H) {
    while (!s.empty() && H > s.top().first) {
        s.pop();
    }
    if (s.empty()) larger.push_back(-1);
    else larger.push_back(s.top().second);
    s.push({H, i});
    i++;
    
    //for(int i=0;i<larger.size();i++) cout<<larger[i]<<" ";
    //cout<<"\n";
}

void serve() {
    start += 1;
}

int query(int N) {
    if (larger[N+start-1] == -1) return larger[N+start-1];
    else return max(larger[N+start-1]-start, -1);
}
