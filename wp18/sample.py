import random,itertools
r=random.Random(18024)
a='abcdefghijklmno'
for i in range(8):print(*[''.join(r.sample(a,15)) for j in range(64)])
