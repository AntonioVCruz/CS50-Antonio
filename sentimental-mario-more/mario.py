while True:
    try:
        p = int(input("Height: "))
        if p in range(1, 9):
            break
    except:
        continue

for i in range(p):
    print(" " * (p - i - 1) + "#" * (i + 1) + "  " + "#" * (i + 1))
