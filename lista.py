import random

a = [[column for column in range(10)] for row in range(10)]
s = 0

for i in range(10):
    for j in range(10):
        a[i][j] = random.randint(1, 10)
        s += a[i][j]

print(f"A soma de todos os valores da matriz equivale a {s}")

b = [[column for column in range(10)] for row in range(10)]

for i in range(10):
    for j in range(10):
        b[i][j] = a[i][j] * 3
