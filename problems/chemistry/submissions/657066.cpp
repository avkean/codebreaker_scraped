#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
cin.tie(0);
ios::sync_with_stdio(0);
int n;
cin >> n;
vector<int> f(21, 0);
for (int i = 0; i < n; i++) {
int x;
cin >> x;
f[x + 10]++;
}
vector<bool> b(2e6 + 1, 0);
b[1e6] = 1;
vector<int> a;
for (int i = 0; i < 21; i++) {
if (!f[i]) {
continue;
}
int msb;
for (int j = 25; j >= 0; j--) {
if ((1 << j) & f[i]) {
msb = j;
break;
}
}
if (!(f[i] & (f[i] + 1))) {
for (int j = 0; j <= msb; j++) {
a.push_back((i - 10) * (1 << j));
}
}
else {
for (int j = 0; j < msb; j++) {
a.push_back((i - 10) * (1 << j));
}
a.push_back((i - 10) * (f[i] - (1 << msb) + 1));
}
}
for (int i = 0; i < a.size(); i++) {
if (a[i] >= 0) {
for (int j = 2e6; j >= 0; j--) {
if (b[j]) {
b[j + a[i]] = 1;
}
}
}
else {
for (int j = 0; j <= 2e6; j++) {
if (b[j]) {
b[j + a[i]] = 1;
}
}
}
}
int ans = 0;
for (int i = 0; i <= 2e6; i++) {
if (b[i]) {
ans++;
}
}
cout << ans;

return 0;
}

