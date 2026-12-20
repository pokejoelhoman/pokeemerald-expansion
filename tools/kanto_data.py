"""Compile the checked-in FireRed tables into C initializers for the run."""
import json
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1]
out = root / 'src/data/run'
data = json.loads((root / 'tools/learnset_helpers/porymoves_files/frlg.json').read_text())
species = list(data)[:151]
assert species[0] == 'BULBASAUR' and species[-1] == 'MEW'
tables = []
for field, ctype, terminator in [('LevelMoves', 'struct LevelUpMove', '{LEVEL_UP_MOVE_END, 0}'),
                                  ('TMMoves', 'u16', 'MOVE_UNAVAILABLE')]:
    tables.append(f'static const {ctype} *const sKanto{field}[SPECIES_MEW + 1] = {{')
    for name in species:
        moves = data[name][field]
        if field == 'LevelMoves':
            moves = ['{%s, %s}' % (m['Move'], m['Level']) for m in sorted(moves, key=lambda m: m['Level'])]
            assert moves
        tables.append(f'    [SPECIES_{name}] = (const {ctype}[]){{' + ', '.join(moves + [terminator]) + '},')
    tables.append('};')
(out / 'learnsets.inc').write_text('\n'.join(tables) + '\n')

classes = ['BUG_CATCHER','HIKER','LASS','SCIENTIST','TEAM_ROCKET','COOLTRAINER','BIKER',
           'SWIMMER','PSYCHIC','BIRD_KEEPER','BLACK_BELT','FISHERMAN']
parties = (root / 'src/data/trainers_frlg.party').read_text()
rows = []
for kind in classes:
    ids = re.findall(r'^=== (TRAINER_' + kind + r'_\w+) ===$', parties, re.M)
    ids = [i for i in ids if 'KOICHI' not in i and not re.search(r'_\d+$', i)]
    assert ids
    rows.append(f'    [{kind}] = (const u16[]){{' + ', '.join(ids) + ', 0},')
(out / 'trainers.inc').write_text('\n'.join(rows) + '\n')
