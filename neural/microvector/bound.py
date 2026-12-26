from pathlib import Path
lines=Path('tune1.net').read_text().splitlines()
assert lines[63:]==['65535 0 1','63487 0 1','65535 0 0.5','10240 0 1']
assert lines[1:]==Path('long.net').read_text().splitlines()[1:]
W=[list(map(int,l.split())) for l in lines[46:62]]
moving={11,13}
assert sum(1<<j for j in moving)==10240
# Superset of components that can still change in the next transition.
for t in range(4,7):
 print('transition ending at',t,'possibly changing',sorted(moving))
 if not moving:break
 moving={j for j in (11,13) if any(W[i][j] for i in moving)}
assert not moving
