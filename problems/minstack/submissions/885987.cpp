#include <bits/stdc++.h>
#include "minstack.h"
using namespace std;
vector<int>s,m;
void push(int X){s.push_back(X);if(m.empty()||X<=m.back())m.push_back(X);else m.push_back(m.back());}
void pop(){if(!s.empty()){s.pop_back();m.pop_back();}}
int top(){return s.back();}
int getMin(){return m.back();}