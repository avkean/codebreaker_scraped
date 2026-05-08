#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("Ofast")

typedef long long ll;
typedef long double ld;
#define ppf pop_front
#define ppb pop_back
#define pf push_front
#define pb push_back
#define fr first
#define sc second
#define mnto(x,y) x = min(x, (__typeof__(x))y)
#define mxto(x,y) x = max(x, (__typeof__(x))y)
#define setval(arr, x) memset(arr, x, sizeof(arr))

const int MOD = 1e9+7;
const int LAST3_BASE = 1000;
const int MAX_STATES = 16000;
static bool allowed_pair[100], allowed_sq[10000];
static int pair_code[10][10];
static int quad_code[10000];

int main() {
  ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
  setval(allowed_pair, 0);
  setval(allowed_sq, 0);
  vector<string> pairs = {"12", "23", "45", "56", "78", "89", "14", "25", "36", "47", "58", "69"};
  for (auto &p : pairs) {
    string t = p;
    sort(t.begin(), t.end());
    int code = (t[0]-'0')*10 + (t[1]-'0');
    allowed_pair[code] = 1;
  }
  vector<string> sq = {"1245", "2356", "4578", "5689"};
  for (auto &q : sq) {
    string t = q;
    sort(t.begin(), t.end());
    int code = 0;
    for (char c : t) code = code*10 + (c-'0');
    allowed_sq[code] = 1;
  }
  for (int c = 0; c < 10; ++c) for (int d = 0; d < 10; ++d) pair_code[c][d] = -1;
  for (int c = 0; c < 10; ++c) for (int d = 1; d <= 9; ++d) {
    if (c == 0 || c == d) {
      pair_code[c][d] = -1;
      continue;
    }
    int x = min(c, d), y = max(c, d), code = x*10 + y;
    pair_code[c][d] = allowed_pair[code] ? code : -1;
  }
  for (int i = 0; i < 10000; ++i) quad_code[i] = -1;
  for (int a = 1; a <= 9; ++a) for (int b = 1; b <= 9; ++b) for (int c = 1; c <= 9; ++c) for (int d = 1; d <= 9; ++d) {
    bool seen[10] = {};
    bool ok = 1;
    int arr[4] = {a, b, c, d};
    for (int k = 0; k < 4; ++k) {
      if (seen[arr[k]]) {
        ok = 0;
        break;
      }
      seen[arr[k]] = 1;
    }
    if (!ok) continue;
    int tmp[4] = {a, b, c, d};
    for (int p = 1; p < 4; ++p) {
      int v = tmp[p], q = p-1;
      while (q >= 0 && tmp[q] > v) {
        tmp[q+1] = tmp[q];
        --q;
      }
      tmp[q+1] = v;
    }
    int code = ((tmp[0]*10 + tmp[1])*10 + tmp[2])*10 + tmp[3];
    if (allowed_sq[code]) quad_code[a*1000 + b*100 + c*10 + d] = code;
  }
  int T;
  cin >> T;
  while (T--) {
    string str;
    cin >> str;
    int N = (int)str.size();
    vector<int> S(N+1);
    for (int i = 1; i <= N; ++i) S[i] = str[i-1]-'0';
    vector<array<int, 3>> key(N+1);
    //precompute keys
    //key[i][0] means key for 1 press
    //key[i][1] means key for 2 press
    //key[i][2] means key for 4 press
    for (int pos = 1; pos <= N; ++pos) {
      key[pos][0] = key[pos][1] = key[pos][2] = -1;
      key[pos][0] = S[pos];
      if (pos >= 2) {
        int a = S[pos-1], b = S[pos];
        if (a != b) {
          int code = min(a, b)*10 + max(a, b);
          if (allowed_pair[code]) key[pos][1] = code;
        }
      }
      if (pos >= 4) {
        int a = S[pos-3], b = S[pos-2], c = S[pos-1], d = S[pos];
        bool seen[10] = {};
        bool ok = 1;
        int arr[4] = {a, b, c, d};
        for (int k = 0; k < 4; ++k) {
          if (seen[arr[k]]) {
            ok = 0;
            break;
          } else seen[arr[k]] = 1;
        }
        if (ok) {
          int tmp[4] = {a, b, c, d};
          for (int p = 1; p < 4; ++p) {
            int v = tmp[p], q = p-1;
            while (q >= 0 && tmp[q] > v) {
              tmp[q+1] = tmp[q];
              --q;
            }
            tmp[q+1] = v;
          }
          int code = ((tmp[0]*10 + tmp[1])*10 + tmp[2])*10 + tmp[3];
          if (allowed_sq[code]) key[pos][2] = code;
        }
      }
    }
    static int cur[MAX_STATES], nxt[MAX_STATES];
    static unsigned char seen_next[MAX_STATES];
    static int active_ids[MAX_STATES], next_ids[MAX_STATES];
    setval(cur, 0);
    setval(nxt, 0);
    setval(seen_next, 0);
    int active_sz = 0, next_sz = 0;
    int init_mask = 8;
    int init_last3 = 0;
    int init_id = init_mask * LAST3_BASE + init_last3;
    cur[init_id] = 1;
    active_ids[active_sz++] = init_id;
    for (int i = 0; i < N; ++i) {
      for (int j = 0; j < next_sz; ++j) {
        int id = next_ids[j];
        nxt[id] = 0;
        seen_next[id] = 0;
      }
      next_sz = 0;
      int pos = i+1;
      int cand_buf[7];
      int cand_sz = 0;
      for (int off = -3; off <= 3; ++off) {
        int p = pos + off;
        if (p >= 1 && p <= N) cand_buf[cand_sz++] = S[p];
      }
      sort(cand_buf, cand_buf + cand_sz);
      cand_sz = unique(cand_buf, cand_buf + cand_sz) - cand_buf;
      //capture unique numbers from up to last 7 indexes
      for (int ai = 0; ai < active_sz; ++ai) {
        int id = active_ids[ai], ways = cur[id];
        if (!ways) continue;
        int last3 = id % LAST3_BASE;
        int mask = id / LAST3_BASE;
        int a = last3 / 100;
        int b = (last3 / 10) % 10;
        int c = last3 % 10;
        int last2 = last3 % 100;
        int max_bar = -1;
        if (mask & 8) max_bar = 3;
        else if (mask & 4) max_bar = 2;
        else if (mask & 2) max_bar = 1;
        else if (mask & 1) max_bar = 0;
        if (max_bar < 0) continue;
        for (int ci = 0; ci < cand_sz; ++ci) {
          int d = cand_buf[ci];
          int new_last3 = last2 * 10 + d;
          bool newdp = 0;
          //ability to turn into 1 digit press
          if ((mask & (1<<3)) && key[pos][0] == d) newdp = 1;
          else {
            //ability to turn into 2 digit press
            int pc = pair_code[c][d];
            if (pc != -1 && (mask & (1<<2)) && pc == key[pos][1]) newdp = 1;
            else {
              //ability to turn into 4 digit press
              if (a != 0 && (mask & 1)) {
                int idx = a*1000 + b*100 + c*10 + d;
                int qcode = quad_code[idx];
                if (qcode != -1 && qcode == key[pos][2]) newdp = 1;
              }
            }
          }
          //update dp
          int new_mask = ((mask >> 1) & 7) | ((newdp ? 1 : 0) << 3);
          if (new_mask == 0) continue;
          int new_id = new_mask * LAST3_BASE + new_last3;
          if (!seen_next[new_id]) {
            seen_next[new_id] = 1;
            next_ids[next_sz++] = new_id;
          }
          int v = nxt[new_id] + ways;
          if (v >= MOD) v -= MOD;
          nxt[new_id] = v;
        }
      }
      //reset the rolling dp arrays
      for (int ai = 0; ai < active_sz; ++ai) cur[active_ids[ai]] = 0;
      active_sz = next_sz;
      for (int k = 0; k < active_sz; ++k) {
        int id = next_ids[k];
        active_ids[k] = id;
        cur[id] = nxt[id];
      }
    }
    //check whichever sub-combination ends with a 1-digit press
    int ans = 0;
    for (int ai = 0; ai < active_sz; ++ai) {
      int id = active_ids[ai];
      int mask = id / LAST3_BASE;
      if (mask & (1<<3)) {
        ans += cur[id];
        if (ans >= MOD) ans -= MOD;
      }
    }
    cout << ans << '\n';
  }
}