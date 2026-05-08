#include <cstdio>
#include <cinttypes>

static inline uint32_t umin(uint32_t a, uint32_t b) {
    return a < b ? a : b;
}

int st[17][100001];

int main (int argc, char *argv[]) {
  
  int n, q;

  scanf("%d%d", &n, &q);

  for (int i = 0; i < n; i++) {
    scanf("%d", &st[0][i]);
  }

  int end = n;
  for (int pow = 1; pow < 17; pow++) {
    int step = (1 << (pow-1));
    end -= step;
    for (int i = 0; i < end; i++) {
      st[pow][i] = umin(st[pow-1][i], st[pow-1][i+step]);
    }
  }

  for (int i = 0; i < q; i++) {
    int start, end;
    scanf("%d%d", &start, &end);
    start--; end--;
    int len = end - start + 1;
    // bit hack to find highest bit
    int pow = (31 - __builtin_clz(len));
    int offset = len ^ (1 << pow);
    // printf("pow: %d, offset: %d\n", pow, offset);
    printf("%d\n", umin(st[pow][start], st[pow][start+offset]));
  }

  return 0;
}
