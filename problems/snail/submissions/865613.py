import sys
input = sys.stdin.readline

H, N = map(int, input().split())
P = list(map(int, input().split()))

# simulate up to 2N phases
sim = [0] * (2 * N + 1)

for i in range(2 * N):
    sim[i + 1] = max(0, sim[i] + P[i % N])

    if sim[i + 1] >= H:
        print(i // N, i % N)
        sys.exit(0)

# compute total increment per day
total = sum(P)

# if cannot progress
if total <= 0:
    print(-1, -1)
    sys.exit(0)

# try each phase
INF = 10**30
best_day = INF
best_phase = -1

for i in range(N):
    cur_height = sim[N + i + 1]  # day 1 baseline

    if cur_height >= H:
        continue

    need = H - cur_height

    # ceil division
    extra_days = (need + total - 1) // total

    total_days = 1 + extra_days

    if total_days < best_day:
        best_day = total_days
        best_phase = i

print(best_day, best_phase)