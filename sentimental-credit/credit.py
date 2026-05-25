import re


def main():
    n = input("Number: ")
    l = len(n)
    strt = {"amex": "^35|37", "visa": "^4", "mastercard": "^[5][0-5]"}

    if luhn(n):
        if l == 15 and re.match(strt["amex"], n):
            print("AMEX")
        elif l == 13 and re.match(strt["visa"], n) or l == 16 and re.match(strt["visa"], n):
            print("VISA")
        elif l == 16 and re.match(strt["mastercard"], n):
            print("MASTERCARD")
        else:
            print("INVALID")
    else:
        print("INVALID")


def luhn(n):
    a = n[::-1]
    b = 0
    c = 0
    for i in range(len(a)):
        if c == 0:
            c += 1
            b += int(a[i])
        else:
            c -= 1
            if int(a[i]) > 4:
                digits = str((int(a[i]) * 2))
                for digit in digits:
                    d = int(digit)
                    b += d
            else:
                b += (int(a[i]) * 2)

    if str(b)[-1:] == "0":
        return 1
    else:
        return 0


main()
