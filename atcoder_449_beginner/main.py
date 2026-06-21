l, r, d, u = [int(r) for r in input().split()]
ans = 0
for i in range(l, r + 1):
    for j in range(d, u + 1):
        if max(abs(i), abs(j)) % 2 == 0:
            ans += 1

print(ans)
