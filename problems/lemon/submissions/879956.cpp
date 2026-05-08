#include "lemon.h"
#include <bits/stdc++.h>
using namespace std;

static string bits_fixed(unsigned int v, int len) {
    string s(len, '0');
    for (int i = len - 1; i >= 0; --i) {
        s[i] = char('0' + (v & 1));
        v >>= 1;
    }
    return s;
}

static int bits_read(const string &s, int l, int r) {
    int v = 0;
    for (int i = l; i < r; ++i) v = (v << 1) | (s[i] - '0');
    return v;
}

static uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

static int current_subtask = 0;

static int sub1_n;
static int sub1_pos;
static bool sub1_seen;
static bool sub1_tail_mode;
static bool sub1_outside_mode;
static bool sub1_eat_next;
static int sub1_tail_start;
static int sub1_tail_idx[505];
static int sub1_tail_order[32];
static bool sub1_tail_set[505];
static bool sub1_pair_take[32];

static int pair_rank_32(int a, int b) {
    int r = 0;
    for (int i = 0; i < a; ++i) r += 31 - i;
    r += b - a - 1;
    return r;
}

static pair<int,int> rank_pair_32(int r) {
    for (int a = 0; a < 32; ++a) {
        int cnt = 31 - a;
        if (r < cnt) return {a, a + 1 + r};
        r -= cnt;
    }
    return {0, 1};
}

static vector<int> sub2_codes;
static int sub2_inv[1 << 10];
static bool sub2_ready = false;
static const int SUB2_M = 10;
static const int SUB2_BITS_IDX = 21;
static const int SUB2_MAXF = 1 << SUB2_BITS_IDX;
static int sub2_n;
static int sub2_pos;
static bool sub2_seen;
static bool sub2_tail_mode;
static bool sub2_outside_mode;
static int sub2_tail_start;
static int sub2_idx;
static int sub2_xorT;
static int sub2_mask;
static int sub2_tail_color[505];
static bool sub2_tail_set[505];
static int sub2_tail_list[10];

static inline int sub2_color(int idx, int label1) {
    uint64_t z = (uint64_t)(idx + 1) * 0x9e3779b97f4a7c15ULL ^ (uint64_t)label1 * 0xbf58476d1ce4e5b9ULL;
    return (int)(splitmix64(z) % 10ULL);
}

static void sub2_build() {
    if (sub2_ready) return;
    memset(sub2_inv, -1, sizeof(sub2_inv));
    for (int mask = 0; mask < (1 << 10) && (int)sub2_codes.size() < 500; ++mask) {
        int pc = __builtin_popcount((unsigned)mask);
        if (pc <= 8) {
            sub2_inv[mask] = (int)sub2_codes.size() + 1;
            sub2_codes.push_back(mask);
        }
    }
    sub2_ready = true;
}

static int gcd3(int a, int b) {
    while (b) { a %= b; swap(a, b); }
    return a;
}

static vector<int> g3_valid_masks;
static int g3_pair_id[9][505];
static int g3_pair_elements[9][255][2];
static bool g3_built = false;
static int g3_N;
static int g3_f;
static set<int> g3_T;
static set<int> g3_P;
static vector<int> g3_sorted_pairs;
static bool g3_seen_lemon;
static bool g3_lemon_in_TP;
static int g3_pos;
static int g3_mask;

static void g3_build_masks() {
    if (!g3_valid_masks.empty()) return;
    for (int i = 0; i < 512; i++) {
        int c = __builtin_popcount((unsigned)i);
        if (c != 8 && c != 9) g3_valid_masks.push_back(i);
    }
}

static void g3_build_families(int n) {
    if (g3_built) return;
    vector<int> k_vals;
    int preferred_k[] = {1, 3, 7, 13, 27, 53, 107, 213};
    for (int k : preferred_k) if (gcd3(k, n) == 1) k_vals.push_back(k);
    int cur_k = 1;
    while ((int)k_vals.size() < 9) {
        if (gcd3(cur_k, n) == 1) {
            bool used = false;
            for (int x : k_vals) if (x == cur_k) used = true;
            if (!used) k_vals.push_back(cur_k);
        }
        cur_k++;
    }
    for (int f = 0; f < 9; f++) {
        int k = (f == 1) ? k_vals[0] : k_vals[(f == 0) ? 0 : f - 1];
        int S = (f == 1) ? 1 : 0;
        for (int m = 0; m < n / 2; m++) {
            int u = (S + 2LL * m * k) % n;
            int v = (S + (2LL * m + 1) * k) % n;
            g3_pair_elements[f][m][0] = u;
            g3_pair_elements[f][m][1] = v;
            g3_pair_id[f][u] = m;
            g3_pair_id[f][v] = m;
        }
    }
    g3_built = true;
}

string init(int subtask, int n, vector<int> p) {
    current_subtask = subtask;
    if (subtask == 1) {
        sub1_n = n;
        sub1_pos = 0;
        sub1_seen = false;
        sub1_tail_mode = false;
        sub1_outside_mode = false;
        sub1_eat_next = false;
        sub1_tail_start = n - 32;
        memset(sub1_tail_idx, -1, sizeof(sub1_tail_idx));
        memset(sub1_tail_set, 0, sizeof(sub1_tail_set));
        memset(sub1_pair_take, 0, sizeof(sub1_pair_take));
        string b;
        b.reserve(288);
        for (int i = 0; i < 32; ++i) {
            int x = p[n - 31 + i];
            sub1_tail_order[i] = x;
            sub1_tail_idx[x] = i;
            sub1_tail_set[x] = true;
            b += bits_fixed((unsigned)(x - 1), 9);
        }
        return b;
    }
    if (subtask == 2) {
        sub2_build();
        sub2_n = n;
        sub2_pos = 0;
        sub2_seen = false;
        sub2_tail_mode = false;
        sub2_outside_mode = false;
        sub2_tail_start = n - SUB2_M;
        sub2_idx = -1;
        sub2_xorT = 0;
        sub2_mask = 0;
        memset(sub2_tail_color, -1, sizeof(sub2_tail_color));
        memset(sub2_tail_set, 0, sizeof(sub2_tail_set));
        for (int i = 0; i < SUB2_M; ++i) {
            int x = p[n - SUB2_M + 1 + i];
            sub2_tail_list[i] = x;
            sub2_tail_set[x] = true;
            sub2_xorT ^= x;
        }
        for (int idx = 0; idx < SUB2_MAXF; ++idx) {
            int used = 0;
            bool ok = true;
            for (int i = 0; i < SUB2_M; ++i) {
                int c = sub2_color(idx, sub2_tail_list[i]);
                if (used & (1 << c)) { ok = false; break; }
                used |= 1 << c;
            }
            if (ok) {
                sub2_idx = idx;
                break;
            }
        }
        if (sub2_idx < 0) sub2_idx = 0;
        for (int i = 0; i < SUB2_M; ++i) {
            int x = sub2_tail_list[i];
            sub2_tail_color[x] = sub2_color(sub2_idx, x);
        }
        string b = bits_fixed((unsigned)sub2_idx, SUB2_BITS_IDX) + bits_fixed((unsigned)sub2_xorT, 9);
        return b;
    }
    g3_build_masks();
    g3_build_families(n);
    g3_N = n;
    g3_pos = 0;
    g3_seen_lemon = false;
    g3_lemon_in_TP = false;
    g3_T.clear();
    g3_P.clear();
    g3_sorted_pairs.clear();
    vector<int> T_vec;
    for (int i = n - 9 + 1; i <= n; i++) {
        T_vec.push_back(p[i] - 1);
        g3_T.insert(p[i] - 1);
    }
    g3_f = 0;
    for (int f = 0; f < 9; f++) {
        set<int> pids;
        bool ok = true;
        for (int x : T_vec) {
            if (pids.count(g3_pair_id[f][x])) { ok = false; break; }
            pids.insert(g3_pair_id[f][x]);
        }
        if (ok) { g3_f = f; break; }
    }
    for (int x : T_vec) {
        int pid = g3_pair_id[g3_f][x];
        g3_sorted_pairs.push_back(pid);
        int u = g3_pair_elements[g3_f][pid][0];
        int v = g3_pair_elements[g3_f][pid][1];
        g3_P.insert(u == x ? v : u);
    }
    sort(g3_sorted_pairs.begin(), g3_sorted_pairs.end());
    long long map_val = g3_f + 1;
    string B = "";
    bool found_msb = false;
    for (int i = 3; i >= 0; i--) {
        if ((map_val >> i) & 1) {
            if (!found_msb) found_msb = true;
            else B += '1';
        } else if (found_msb) {
            B += '0';
        }
    }
    return B;
}

static bool receive_fruit_sub1(int id, bool is_lemon) {
    if (!sub1_seen && sub1_pos == sub1_tail_start) sub1_tail_mode = true;
    int idx = sub1_tail_idx[id];
    if (is_lemon) {
        sub1_seen = true;
        if (!sub1_tail_mode) {
            sub1_outside_mode = true;
            int rank = 0;
            for (int x = 1; x <= sub1_n; ++x) {
                if (sub1_tail_set[x]) continue;
                if (x == id) break;
                rank++;
            }
            auto pr = rank_pair_32(rank);
            sub1_pair_take[pr.first] = true;
            sub1_pair_take[pr.second] = true;
        } else {
            if (sub1_pos + 1 < sub1_n) sub1_eat_next = true;
        }
        sub1_pos++;
        return false;
    }
    bool eat = false;
    if (sub1_eat_next) {
        eat = true;
        sub1_eat_next = false;
    } else if (sub1_outside_mode && idx != -1 && sub1_pair_take[idx]) {
        eat = true;
    }
    sub1_pos++;
    return eat;
}

static bool receive_fruit_sub2(int id, bool is_lemon) {
    if (!sub2_seen && sub2_pos == sub2_tail_start) sub2_tail_mode = true;
    if (is_lemon) {
        sub2_seen = true;
        if (!sub2_tail_mode) {
            sub2_outside_mode = true;
            sub2_mask = sub2_codes[id - 1];
        }
        sub2_pos++;
        return false;
    }
    bool eat = false;
    if (sub2_tail_mode) {
        eat = true;
    } else if (sub2_outside_mode && sub2_tail_set[id]) {
        int c = sub2_tail_color[id];
        if (c >= 0 && (sub2_mask & (1 << c))) eat = true;
    }
    sub2_pos++;
    return eat;
}

static bool receive_fruit_sub3(int id, bool is_lemon) {
    int x = id - 1;
    bool in_T = g3_T.count(x);
    bool in_P = g3_P.count(x);
    if (g3_pos == g3_N - 9 && !g3_seen_lemon) g3_lemon_in_TP = true;
    g3_pos++;
    if (is_lemon) {
        g3_seen_lemon = true;
        if (in_T || in_P) {
            g3_lemon_in_TP = true;
        } else {
            int rank = 0;
            for (int i = 0; i < g3_N; i++) {
                if (g3_T.count(i) || g3_P.count(i)) continue;
                if (i == x) break;
                rank++;
            }
            g3_mask = g3_valid_masks[rank];
        }
        return false;
    }
    if (g3_lemon_in_TP) {
        return in_T || in_P;
    } else {
        if (in_P) return true;
        if (in_T) {
            int pid = g3_pair_id[g3_f][x];
            int bit_idx = -1;
            for (int i = 0; i < 9; i++) if (g3_sorted_pairs[i] == pid) { bit_idx = i; break; }
            return (g3_mask >> bit_idx) & 1;
        }
        return false;
    }
}

bool receive_fruit(int id, bool is_lemon) {
    if (current_subtask == 1) return receive_fruit_sub1(id, is_lemon);
    if (current_subtask == 2) return receive_fruit_sub2(id, is_lemon);
    return receive_fruit_sub3(id, is_lemon);
}

int answer(int subtask, int n, string b, vector<int> uneaten) {
    current_subtask = subtask;
    if (subtask == 1) {
        int tail_order[32], pos[505];
        bool tail_set[505];
        memset(pos, -1, sizeof(pos));
        memset(tail_set, 0, sizeof(tail_set));
        for (int i = 0; i < 32; ++i) {
            int x = bits_read(b, 9 * i, 9 * (i + 1)) + 1;
            tail_order[i] = x;
            pos[x] = i;
            tail_set[x] = true;
        }
        vector<int> eaten;
        vector<char> is_uneaten(n + 1, 0);
        for (int x : uneaten) if (x >= 1 && x <= n) is_uneaten[x] = 1;
        for (int x = 1; x <= n; ++x) if (!is_uneaten[x]) eaten.push_back(x);
        if ((int)eaten.size() == 0) return tail_order[31];
        if ((int)eaten.size() == 1) return tail_order[pos[eaten[0]] - 1];
        int a = pos[eaten[0]], c = pos[eaten[1]];
        if (a > c) swap(a, c);
        int rank = pair_rank_32(a, c);
        for (int x = 1; x <= n; ++x) {
            if (tail_set[x]) continue;
            if (rank == 0) return x;
            rank--;
        }
        return 1;
    }
    if (subtask == 2) {
        sub2_build();
        int idx = bits_read(b, 0, SUB2_BITS_IDX);
        int xorT = bits_read(b, SUB2_BITS_IDX, SUB2_BITS_IDX + 9);
        int mask = 0;
        int xorE = 0;
        vector<char> is_uneaten(n + 1, 0);
        for (int x : uneaten) if (x >= 1 && x <= n) is_uneaten[x] = 1;
        for (int x = 1; x <= n; ++x) if (!is_uneaten[x]) {
            xorE ^= x;
            int c = sub2_color(idx, x);
            mask |= 1 << c;
        }
        if (__builtin_popcount((unsigned)mask) == 9) return xorT ^ xorE;
        if (sub2_inv[mask] != -1) return sub2_inv[mask];
        return 1;
    }
    g3_build_masks();
    g3_build_families(n);
    long long map_val = 1;
    for (char c : b) map_val = (map_val << 1) | (c - '0');
    int f = map_val - 1;
    set<int> eaten;
    for (int i = 0; i < n; i++) eaten.insert(i);
    for (int id : uneaten) eaten.erase(id - 1);
    int eaten_count[255] = {0};
    for (int x : eaten) eaten_count[g3_pair_id[f][x]]++;
    int c2 = 0, c1 = 0;
    for (int i = 0; i < n / 2; i++) {
        if (eaten_count[i] == 2) c2++;
        else if (eaten_count[i] == 1) c1++;
    }
    if (c2 == 8 && c1 == 1) {
        for (int i = 0; i < n / 2; i++) if (eaten_count[i] == 1) {
            int u = g3_pair_elements[f][i][0];
            int v = g3_pair_elements[f][i][1];
            if (!eaten.count(u)) return u + 1;
            if (!eaten.count(v)) return v + 1;
        }
    }
    vector<int> sp;
    for (int i = 0; i < n / 2; i++) if (eaten_count[i] >= 1) sp.push_back(i);
    sort(sp.begin(), sp.end());
    int mask = 0;
    for (int i = 0; i < 9; i++) if (eaten_count[sp[i]] == 2) mask |= 1 << i;
    int rank = -1;
    for (int i = 0; i < (int)g3_valid_masks.size(); i++) if (g3_valid_masks[i] == mask) { rank = i; break; }
    set<int> TP;
    for (int pid : sp) {
        TP.insert(g3_pair_elements[f][pid][0]);
        TP.insert(g3_pair_elements[f][pid][1]);
    }
    for (int i = 0; i < n; i++) {
        if (TP.count(i)) continue;
        if (rank == 0) return i + 1;
        rank--;
    }
    return 1;
}