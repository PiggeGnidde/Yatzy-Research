import itertools
a='abcdefghijklmno'
print(*[''.join(x for x in a if x not in p)+''.join(p) for p in itertools.permutations(a,6)])
