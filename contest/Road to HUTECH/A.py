import math
import sys
input = sys.stdin.readline

for i in range(int(input())):
    n, m, k = map(int, input().split())
    a = list(map(int, input().split()))
    b = list(map(int, input().split()))

    L = n * m // math.gcd(n, m)
    k %= L

    for j in range(k):
        x = i % n
        y = i % m
        if a[x] > b[y]:
            a[x], b[y] = b[y], a[x]

    print(*a)
    print(*b)
