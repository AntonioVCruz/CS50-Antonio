import cs50

while True:
    try:
        change = 100 * cs50.get_float("Change: ")
        if change >= 0:
            break
    except:
        continue

coins = (25, 10, 5, 1)
n = 0

for coin in coins:
    n += change // coin
    change %= coin

print(n)
