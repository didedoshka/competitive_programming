a = [int(s) for s in input().split()]

s = sum(a)
if s % 4 != 0:
    print(-1)
    exit(0)

a.sort()
k = s // 4
z = 0
b = 0
l = 0
for i in range(4):
    a[i] -= k
    if a[i] == 0:
        z += 1
    elif a[i] < 0:
        l += 1
    else:
        b += 1

if z == 4:
    print(0)
    exit(0)

if z == 2:
    print(1)
    exit(0)

if z == 1:
    print(2)
    exit(0)

if l == 1 or b == 1:
    print(3)
    exit(0)

if a[0] + a[3] == 0:
    print(2)
    exit(0)

print(3)


