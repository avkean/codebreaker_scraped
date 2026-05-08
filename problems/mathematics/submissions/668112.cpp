#include <bits/stdc++.h>
using namespace std;
// source: kactl
template<class F>
double integrate(double a, double b, F f, int n) {
double h = (b - a) / (2 * n), v = f(a) + f(b);
for(int i=1;i<2*n;i++)
v += f(a + i * h) * (i & 1 ? 4 : 2);
return v * h / 3;
}
const double PI = acos(-1);
double f1(double x) {
return 4 * PI / (x * x + 1);
}
double f2(double x) {
return sqrt(0.25 + (x - 1) / (x * x * x));
}
int main() {
cout << fixed << setprecision(10);
int q;
cin >> q;
while(q--) {
int t; double y, x;
cin >> t >> y >> x;
if(t == 1)
cout << integrate(y,x,f1,100) << "\n";
else {
double r = pow(y / x, 0.5);
double ans = 0;
for(int i=0;i<4;i++)
ans += integrate(4/y/y * pow(r,i), 4/y/y * pow(r,i+1), f2, 20);
cout << -2 * PI * ans << "\n";
}
}
}