N = int(input())
S = input().strip()

pos = [i for i in range(N - 2) if S[i:i+3] == "727"]

if not pos:
    print(1, 1)
else:
    best_len = run_len = 1
    best_start = run_start = pos[0]

    for i in range(1, len(pos)):
        if pos[i] - pos[i-1] == 2:
            run_len += 1
            if run_len > best_len:
                best_len, best_start = run_len, run_start
        else:
            run_len, run_start = 1, pos[i]

    print(best_start + 1, min(N, best_start + 2 * best_len + 1))