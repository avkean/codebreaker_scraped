#include <bits/stdc++.h>
using namespace std;

#define int long long
pair<int,pair<int,int>> p[300000];

pair<int,pair<int,int>> get_p(int n) {
    if (p[n].first == n) return p[n];
    else return p[n] = get_p(p[n].first);
}

void join(int x, int y) {
    x = get_p(x).first;
    y = get_p(y).first;
    auto tmp1 = p[x];
    auto tmp2 = p[y];
    p[y] = {x, {tmp1.second.first+tmp2.second.first,tmp1.second.second+tmp2.second.second}};
    p[x] = {x, {tmp1.second.first+tmp2.second.first,tmp1.second.second+tmp2.second.second}};
}

signed main() {
	ios_base::sync_with_stdio(false),cin.tie(0),cout.tie(0);
    int n, q; cin >> n >> q;
    int a[300000]; for (int i = 0; i < n; i++) cin >> a[i];
    for (int i =0; i < n; i++) p[i] = {i, {1,a[i]}};
    int total = 0;
    for (int i =0; i < n; i++) total += a[i];
    for (int i = n-1; i > 0; i--) {
        if (get_p(i).second.second > 0) {
            total += get_p(i).second.second;
            join(i-1, i);
        }
    }
    cout << total << '\n';
    //so now you have the connected components.
    int left = 0;
    int add_pos = n;
    while (q--) {
        int x; cin >> x;
        if (x == 1) {
            //easy! just delete this thing
            total -= get_p(left).second.second;
            if (get_p(left).second.first != 1) {
                auto tmp = p[left];
                p[left] = {left+1, {0,0}};
                p[left+1] = {left+1, {tmp.second.first-1, tmp.second.second-a[left]}};
            }
			left++;
        }
        else {
            int add; cin >> add;
            a[add_pos] = add;
            p[add_pos] = {add_pos, {1, add}};
            int tmp = add_pos;
            add_pos++;
            total += add;
            while (tmp > left) {
                //see if can union with previous set.
                if (get_p(tmp).second.second > 0) {
                    auto prev = get_p(tmp-1);
                    total += prev.second.first*get_p(tmp).second.second;
                    join(prev.first, tmp);
                    tmp = prev.first;
                }
                else break;
            }
        }
        cout << total << '\n';
    }
}