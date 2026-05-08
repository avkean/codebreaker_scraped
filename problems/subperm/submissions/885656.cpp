#include <bits/stdc++.h>
using namespace std;

#define ll long long

const int MAXN = 5e6;

ll A[MAXN+5], pref[MAXN+5], freq[MAXN+5], N;
ll lef[MAXN+5], rig[MAXN+5], lst[MAXN+5], ans;

void dnc(ll L, ll R) {
      if (L > R) return;
      if (L == R) {
            ans += (A[L] == 1);
            return;
      }

      ll mid = (L+R)/2;

      auto add = [&](ll idx, ll z) {
            if (idx >= 0) freq[idx] += z;
      };

      pref[mid] = 0;
      for (int i = mid+1; i <= R; i++) pref[i] = max(pref[i-1], A[i]);

      ll start = -1, lf = mid+1, rg = mid;
      for (int i = mid+1; i <= R; i++) {
            if (A[i] == 1 || lef[i] >= mid+1) break;
            rg = i;
            add(pref[i]-(i-mid+1), 1);
      }

      // 1nya di kiri
      
      ll MX = 0, ptr = R+1;
      for (int i = mid; i >= L; --i) {
            MX = max(MX, A[i]);
            ptr = min(ptr, rig[i]);
            if (ptr <= mid) break;
            if (A[i] == 1) start = i;
            if (start != -1) {
                  while (rg >= mid+1 && ptr <= rg) {
                        if (lf <= rg) add(pref[rg]-(rg-mid+1), -1);
                        rg--;
                  }
                  while (lf <= R && MX > pref[lf]) {
                        if (lf <= rg) add(pref[lf]-(lf-mid+1), -1);
                        lf++;
                  }
                  // kasus dmn MXny di kiri
                  if (i+MX-1 < min(lf, rg+1) && i+MX-1 >= mid+1) {
                        ans++;
                  }
                  // kasus dmn MXny di kanan
                  if (lf <= rg) ans += freq[mid-i];
            }
      }
            
      for (int i = mid+1; i <= R; i++) {
            if (pref[i]-(i-mid+1) >= 0) freq[pref[i]-(i-mid+1)] = 0;
      }

      // 1nya di kanan

      MX = 0, ptr = R+1;
      start = -1, lf = mid+1, rg = mid;

      for (int i = mid+1; i <= R; i++) {
            if (lef[i] >= mid+1) break;
            if (A[i] == 1) {
                  if (start != -1) break;
                  start = i;
                  lf = i;
            }
            if (start != -1) add(pref[i]-(i-mid+1), 1);
            rg = i;
      }

      if (start != -1) {
            for (int i = mid; i >= L; --i) {
                  MX = max(MX, A[i]);
                  ptr = min(ptr, rig[i]);
                  if (ptr <= mid || A[i] == 1) break;
                  while (rg >= mid+1 && ptr <= rg) {
                        if (lf <= rg) add(pref[rg]-(rg-mid+1), -1);
                        rg--;
                  }
                  while (lf <= R && MX > pref[lf]) {
                        if (lf <= rg) add(pref[lf]-(lf-mid+1), -1);
                        lf++;
                  }
                  // kasus dmn MXny di kiri
                  if (i+MX-1 < min(lf, rg+1) && i+MX-1 >= start) {
                        ans++;
                  }
                  // kasus dmn MXny di kanan
                  if (lf <= rg) ans += freq[mid-i];
            }
      }

      for (int i = mid+1; i <= R; i++) {
            if (pref[i]-(i-mid+1) >= 0) freq[pref[i]-(i-mid+1)] = 0;
      }

      dnc(L, mid);
      dnc(mid+1, R);
}

long long count_subperm(int n, vector <int> a) {
      N = n;
      for (int i = 1; i <= N; i++) {
            A[i] = a[i-1];
            lef[i] = lst[A[i]];
            lst[A[i]] = i;
      }
      for (int i = 1; i <= N; i++) lst[i] = N+1;
      for (int i = N; i >= 1; --i) {
            rig[i] = lst[A[i]];
            lst[A[i]] = i;
      }

      dnc(1, N);
      return ans;
}
