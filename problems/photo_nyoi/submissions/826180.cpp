#include <algorithm>
#include <cstdio>
#include <vector>

class FastScanner {
  static const size_t BUFSIZE = 1 << 20;
  char buf[BUFSIZE];
  size_t idx = 0, size = 0;

  inline char readChar() {
    if (idx >= size) {
      size = std::fread(buf, 1, BUFSIZE, stdin);
      idx = 0;
      if (size == 0) return 0;
    }
    return buf[idx++];
  }

public:
  template <typename T>
  bool nextInt(T &out) {
    char c = readChar();
    if (!c) return false;
    while (c <= ' ') {
      c = readChar();
      if (!c) return false;
    }
    T sign = 1;
    if (c == '-') {
      sign = -1;
      c = readChar();
    }
    T val = 0;
    while (c > ' ') {
      val = val * 10 + (c - '0');
      c = readChar();
    }
    out = val * sign;
    return true;
  }
};

class FastOutput {
  static const size_t BUFSIZE = 1 << 20;
  char buf[BUFSIZE];
  size_t idx = 0;

public:
  ~FastOutput() { flush(); }

  inline void pushChar(char c) {
    if (idx >= BUFSIZE) {
      std::fwrite(buf, 1, idx, stdout);
      idx = 0;
    }
    buf[idx++] = c;
  }

  template <typename T>
  void writeInt(T x) {
    if (x == 0) {
      pushChar('0');
      return;
    }
    if (x < 0) {
      pushChar('-');
      x = -x;
    }
    char tmp[24];
    int len = 0;
    while (x > 0) {
      tmp[len++] = char('0' + (x % 10));
      x /= 10;
    }
    for (int i = len - 1; i >= 0; --i) pushChar(tmp[i]);
  }

  void flush() {
    if (idx) {
      std::fwrite(buf, 1, idx, stdout);
      idx = 0;
    }
  }
};

int main() {
  FastScanner fs;
  int n = 0, k = 0;
  if (!fs.nextInt(n)) return 0;
  fs.nextInt(k);
  std::vector<int> a(n);
  for (int i = 0; i < n; ++i) fs.nextInt(a[i]);

  if (k <= 1 || n <= 1) {
    FastOutput fo;
    for (int i = 0; i < n; ++i) {
      if (i) fo.pushChar(' ');
      fo.writeInt(a[i]);
    }
    fo.pushChar('\n');
    return 0;
  }

  std::vector<int> minSuffix(n + 1, 0);
  const int INF = 0x3f3f3f3f;
  minSuffix[n] = INF;
  for (int i = n - 1; i >= 0; --i) {
    int v = a[i];
    int next = minSuffix[i + 1];
    minSuffix[i] = (v < next ? v : next);
  }

  int p = -1;
  for (int i = 0; i + 1 < n; ++i) {
    if (minSuffix[i + 1] < a[i]) {
      p = i;
      break;
    }
  }

  if (p == -1) {
    FastOutput fo;
    for (int i = 0; i < n; ++i) {
      if (i) fo.pushChar(' ');
      fo.writeInt(a[i]);
    }
    fo.pushChar('\n');
    return 0;
  }

  int v = minSuffix[p + 1];
  int q = -1;
  for (int i = n - 1; i > p; --i) {
    if (a[i] == v) {
      q = i;
      break;
    }
  }

  if (k == 2) {
    std::swap(a[p], a[q]);
    FastOutput fo;
    for (int i = 0; i < n; ++i) {
      if (i) fo.pushChar(' ');
      fo.writeInt(a[i]);
    }
    fo.pushChar('\n');
    return 0;
  }

  auto value_at = [&](int idx, int r) -> int {
    if (idx == p) return v;
    if (r == -1) {
      if (idx == q) return a[p];
      return a[idx];
    }
    int ar = a[r];
    if (r < q) {
      if (idx == r) return (a[p] < ar ? a[p] : ar);
      if (idx == q) return (a[p] > ar ? a[p] : ar);
    } else {
      if (idx == q) return (a[p] < ar ? a[p] : ar);
      if (idx == r) return (a[p] > ar ? a[p] : ar);
    }
    return a[idx];
  };

  auto better = [&](int r1, int r2) -> bool {
    if (r1 == r2) return false;
    int idxs[3];
    int cnt = 0;
    idxs[cnt++] = q;
    if (r1 != -1) idxs[cnt++] = r1;
    if (r2 != -1) idxs[cnt++] = r2;
    std::sort(idxs, idxs + cnt);
    int uniq[3];
    int ucnt = 0;
    for (int i = 0; i < cnt; ++i) {
      if (i == 0 || idxs[i] != idxs[i - 1]) uniq[ucnt++] = idxs[i];
    }
    for (int i = 0; i < ucnt; ++i) {
      int idx = uniq[i];
      int v1 = value_at(idx, r1);
      int v2 = value_at(idx, r2);
      if (v1 < v2) return true;
      if (v1 > v2) return false;
    }
    return false;
  };

  int best_r = -1;
  for (int r = p + 1; r < n; ++r) {
    if (r == q) continue;
    if (better(r, best_r)) best_r = r;
  }

  if (best_r == -1) {
    std::swap(a[p], a[q]);
  } else {
    int idxs[3] = {p, q, best_r};
    int vals[3] = {a[p], a[q], a[best_r]};
    std::sort(idxs, idxs + 3);
    std::sort(vals, vals + 3);
    a[idxs[0]] = vals[0];
    a[idxs[1]] = vals[1];
    a[idxs[2]] = vals[2];
  }

  FastOutput fo;
  for (int i = 0; i < n; ++i) {
    if (i) fo.pushChar(' ');
    fo.writeInt(a[i]);
  }
  fo.pushChar('\n');
  return 0;
}
