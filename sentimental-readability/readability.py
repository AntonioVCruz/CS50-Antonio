from cs50 import get_string

text = get_string("Text: ")
a = sum(i.isalpha() for i in text)
w = text.count(" ") + 1
p = text.count(".") + text.count("!") + text.count("?")
l = a / w * 100
s = p / w * 100
index = 0.0588 * l - 0.296 * s - 15.8

if index < 1:
    print("Before Grade 1")
elif index >= 16:
    print("Grade 16+")
else:
    print(f"Grade {round(index)}")
