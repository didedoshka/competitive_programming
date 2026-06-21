a = input()
a = a.replace(',', ' , ')
a = [s.replace(' ', '') for s in a.split()]

b = []

l = 0

for word in a:
    if word == ',':
        b[-1] = b[-1] + ','
    else:
        l = max(l, 3 * len(word))
        b.append(word)


cur_l = l
beg = True
for word in b:
    if cur_l + len(word) + 1 > l:
        cur_l = len(word)
        if not beg:
            print()
        else:
            beg = False
        print(word, end='')
    else:
        cur_l += len(word) + 1
        print(' ' + word, end='')
