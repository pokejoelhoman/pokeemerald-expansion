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

# Both stages can learn the sleep moves even if the player uses a Moon Stone early.
for name in ('JIGGLYPUFF', 'WIGGLYTUFF'):
    moves = [(m['Level'], m['Move']) for m in data[name]['LevelMoves']]
    moves.extend([(18, 'MOVE_DREAM_EATER'), (25, 'MOVE_NIGHTMARE')])
    tables.append(f'static const struct LevelUpMove s{name.title()}MarkerMoves[] = {{')
    tables.extend(f'    {{{move}, {level}}},' for level, move in sorted(moves, key=lambda m: m[0]))
    tables.append('    {LEVEL_UP_MOVE_END, 0},\n};')
(out / 'learnsets.inc').write_text('\n'.join(tables) + '\n')

# PreEvoMoves has no levels and includes event gifts. Look up levels from
# the actual line instead. Only the baby stages are outside the Kanto table.
babies = {
    'PIKACHU': 'PICHU', 'CLEFAIRY': 'CLEFFA', 'JIGGLYPUFF': 'IGGLYBUFF',
    'HITMONLEE': 'TYROGUE', 'HITMONCHAN': 'TYROGUE', 'JYNX': 'SMOOCHUM',
    'ELECTABUZZ': 'ELEKID', 'MAGMAR': 'MAGBY',
}
extras = ['static const struct TutorEntry *const sTutorExtras[SPECIES_MEW + 1] = {']
for name in species:
    entries = []
    if name in babies:
        for m in data[babies[name]]['LevelMoves']:
            entries.append(f"{{{m['Move']}, TUTOR_LEVEL, {m['Level']}}}")
    for field, source in [('TutorMoves', 'TUTOR_NPC'), ('EggMoves', 'TUTOR_EGG')]:
        entries.extend(f'{{{move}, {source}, 0}}' for move in data[name][field])
    if entries:
        extras.append(f'    [SPECIES_{name}] = (const struct TutorEntry[]){{')
        extras.extend('        ' + entry + ',' for entry in entries)
        extras.append('        {MOVE_NONE},\n    },')
extras.append('};')
(out / 'tutors.inc').write_text('\n'.join(extras) + '\n')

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

# Build alternate forms from the same Kanto definitions, including their graphics,
# cry and Dex number. Only the fields listed here differ from the originals.
variants = {
    'PIKACHU_ASH': ('NEVER_GIVE_UP', 'EVO_ITEM, ITEM_THUNDER_STONE, SPECIES_RAICHU_ASH'),
    'RAICHU_ASH': ('NEVER_GIVE_UP', None),
    'MAGIKARP_GOLD': ('SWIFT_SWIM', 'EVO_LEVEL, 20, SPECIES_GYARADOS_GOLD'),
    'GYARADOS_GOLD': ('INTIMIDATE', None),
    'JIGGLYPUFF_MARKER': ('LULLABY', 'EVO_ITEM, ITEM_MOON_STONE, SPECIES_WIGGLYTUFF_MARKER'),
    'WIGGLYTUFF_MARKER': ('LULLABY', None),
    'BUTTERFREE_PINK': ('COMPOUND_EYES', None),
    'SQUIRTLE_SQUAD': ('SQUAD', 'EVO_LEVEL, 16, SPECIES_WARTORTLE_SQUAD'),
    'WARTORTLE_SQUAD': ('SQUAD', 'EVO_LEVEL, 36, SPECIES_BLASTOISE_SQUAD'),
    'BLASTOISE_SQUAD': ('SQUAD', None),
    'PIKACHU_PUKA': ('TORRENT', 'EVO_ITEM, ITEM_THUNDER_STONE, SPECIES_RAICHU_PUKA'),
    'RAICHU_PUKA': ('TORRENT', None),
    'HAUNTER_JOKER': ('JOKESTER', 'EVO_ITEM, ITEM_LINKING_CORD, SPECIES_GENGAR_JOKER'),
    'GENGAR_JOKER': ('JOKESTER', None),
    'PRIMEAPE_CHAMP': ('CHAMPION', None),
    'TENTACRUEL_GIANT': ('TITANIC', None),
    'AERODACTYL_ANCIENT': ('SERENE_GRACE', None),
    'MEW_BUBBLE': ('BUBBLE_POWER', None),
    'CHARIZARD_LAZY': ('TRUANT', None),
    'DITTO_SMILEY': ('IMPOSTER', None),
    'MEOWTH_ROCKET': ('PAYDAY', 'EVO_LEVEL, 28, SPECIES_PERSIAN_ROCKET'),
    'PERSIAN_ROCKET': ('PAYDAY', None),
    'VENUSAUR_CLONE': ('CLONE', None),
    'CHARIZARD_CLONE': ('CLONE', None),
    'BLASTOISE_CLONE': ('CLONE', None),
}
kanto = (root / 'src/data/pokemon/species_info/gen_1_families.h').read_text()
johto = (root / 'src/data/pokemon/species_info/gen_2_families.h').read_text()
variants.update({
    'QUAGSIRE_QUAGGY': ('UNAWARE', None),
    'SMEARGLE_PICASSO': ('PRANKSTER', None),
    'HERACROSS_SAPLING': ('SAP_SIPPER', None),
    'NOCTOWL_HOUDINI': ('MESMERIZE', None),
    'STANTLER_RUDOLPH': ('REINDEER_GAMES', None),
    'MILTANK_MILKSHAKE': ('ROLL_MODEL', None),
    'SHUCKLE_SHUCKIE': ('DONT_MESS', None),
    'DELIBIRD_SANTA': ('SPECIAL_DELIVERY', None),
    'WOBBUFFET_WOBBA': ('RIGHT_BACK', None),
    'RATTATA_JOEY': ('TOP_PERCENTAGE', None),
    'AMPHAROS_AMPHY': ('LIGHTHOUSE', None),
    'SPEAROW_KENYA': ('EXPRESS_DELIVERY', 'EVO_LEVEL, 20, SPECIES_FEAROW_KENYA'),
    'FEAROW_KENYA': ('EXPRESS_DELIVERY', None),
    'LARVITAR_PEBBLES': ('GROWING_COURAGE', 'EVO_LEVEL, 30, SPECIES_PUPITAR_PEBBLES'),
    'PUPITAR_PEBBLES': ('GROWING_COURAGE', 'EVO_LEVEL, 55, SPECIES_TYRANITAR_PEBBLES'),
    'TYRANITAR_PEBBLES': ('UNSTOPPABLE', None),
    'LEDIAN_ONE_PUNCH': ('FOUR_FISTS', None),
    'TOGEPI_OMELETTE': ('EGGSTRAVAGANZA', None),
    'TOGETIC_OMELETTE': ('EGGSTRAVAGANZA', None),
})
hoenn = (root / 'src/data/pokemon/species_info/gen_3_families.h').read_text()
hoenn_variants = {
    'SPINDA_TIPSY': ('CONTRARY', None),
    'KECLEON_INCOGNITO': ('PROTEAN', None),
    'WINGULL_PEEKO': ('DRIZZLE', 'EVO_LEVEL, 25, SPECIES_PELIPPER_PEEKO'),
    'PELIPPER_PEEKO': ('DRIZZLE', None),
    'MUDKIP_MUDKIPZ': ('MUDKIPZ', None),
    'WAILORD_RATING': ('TOO_MUCH_WATER', None),
    'RELICANTH_BRAILLE': ('LIVING_FOSSIL', None),
    'EXPLOUD_SECRET': ('SECRET_KEEPER', None),
    'TORKOAL_SMOKEY': ('WATERWORKS', None),
    'GROVYLE_TWIG': ('SWORDSMAN', 'EVO_LEVEL, 36, SPECIES_SCEPTILE_TWIG'),
    'SCEPTILE_TWIG': ('SWORDSMAN', None),
    'BAGON_DREAMER': ('DREAM_FLIGHT', 'EVO_LEVEL, 30, SPECIES_SHELGON_DREAMER'),
    'SHELGON_DREAMER': ('DREAM_FLIGHT', 'EVO_LEVEL, 50, SPECIES_SALAMENCE_DREAMER'),
    'SALAMENCE_DREAMER': ('AERILATE', None),
    'SWELLOW_VOLTAGE': ('THUNDER_ARMOR', None),
    'FEEBAS_TILES': ('SWIFT_SWIM', 'EVO_LEVEL, 36, SPECIES_MILOTIC_TILES'),
    'MILOTIC_TILES': ('BEAUTY_SLEEP', None),
    'ZIGZAGOON_MENACE': ('SCAVENGER', 'EVO_LEVEL, 20, SPECIES_LINOONE_MENACE'),
    'LINOONE_MENACE': ('SCAVENGER', None),
    'WURMPLE_SURPRISE': ('SHIELD_DUST', 'EVO_LEVEL, 7, SPECIES_SILCOON_SURPRISE, CONDITIONS({IF_PID_UPPER_MODULO_10_GT, 4})}, {EVO_LEVEL, 7, SPECIES_CASCOON_SURPRISE, CONDITIONS({IF_PID_UPPER_MODULO_10_LT, 5})'),
    'SILCOON_SURPRISE': ('SHED_SKIN', 'EVO_LEVEL, 10, SPECIES_BEAUTIFLY_SURPRISE'),
    'CASCOON_SURPRISE': ('SHED_SKIN', 'EVO_LEVEL, 10, SPECIES_DUSTOX_SURPRISE'),
    'BEAUTIFLY_SURPRISE': ('BUTTERFLY_EFFECT', None),
    'DUSTOX_SURPRISE': ('TOXIC_DUST', None),
    'CASTFORM_CLIMATE': ('CLIMATE_CONTROL', None),
    'CASTFORM_CLIMATE_SUN': ('CLIMATE_CONTROL', None),
    'CASTFORM_CLIMATE_RAIN': ('CLIMATE_CONTROL', None),
    'CASTFORM_CLIMATE_HAIL': ('CLIMATE_CONTROL', None),
}
variants.update(hoenn_variants)
forms = []
for name, (ability, evolution) in variants.items():
    base = name.split('_')[0]
    if base == 'CASTFORM':
        base = {'CASTFORM_CLIMATE': 'CASTFORM_NORMAL', 'CASTFORM_CLIMATE_SUN': 'CASTFORM_SUNNY',
                'CASTFORM_CLIMATE_RAIN': 'CASTFORM_RAINY', 'CASTFORM_CLIMATE_HAIL': 'CASTFORM_SNOWY'}[name]
    source = hoenn if name in hoenn_variants else (johto if f'    [SPECIES_{base}] =' in johto else kanto)
    block = source.split(f'    [SPECIES_{base}] =', 1)[1].split('\n    },', 1)[0]
    block = re.sub(r'        \.evolutions = EVOLUTION\(.*?\),\n', '', block + '\n', flags=re.S)
    block = re.sub(r'        \.(abilities|formSpeciesIdTable|formChangeTable) = .*\n', '', block)
    if name.endswith(('_GOLD', '_PEBBLES')):
        block = block.replace('GROWTH_SLOW', 'GROWTH_FAST')
    if name == 'RATTATA_JOEY':
        block = block.replace('GROWTH_MEDIUM_FAST', 'GROWTH_TOP_PERCENTAGE')
    if name == 'DITTO_SMILEY':
        block = block.replace('.baseHP        = 48,', '.baseHP        = 255,')
        assert '.baseHP        = 255,' in block
        start = block.index('        .description =')
        end = block.index('        .pokemonScale', start)
        block = block[:start] + '''        .description = COMPOUND_STRING(
            "It can copy any Pokémon, but its\\n"
            "tiny eyes and silly grin always give\\n"
            "it away. Its stamina is remarkable."),
''' + block[end:]
    overrides = {
        'MUDKIP_MUDKIPZ': dict(HP=95, Attack=100, Defense=85, SpAttack=80, SpDefense=85, Speed=55),
        'SPINDA_TIPSY': dict(HP=80, Attack=80, Defense=80, SpAttack=80, SpDefense=80, Speed=80),
        'KECLEON_INCOGNITO': dict(SpAttack=90),
        'CHARIZARD_LAZY': dict(HP=100, Attack=135, Defense=90, SpAttack=150, SpDefense=95, Speed=100),
        'RATTATA_JOEY': dict(HP=100, Attack=115, Defense=100, SpAttack=85, SpDefense=100, Speed=115),
        'LEDIAN_ONE_PUNCH': dict(HP=55, Attack=95, Defense=50, SpAttack=95, SpDefense=110, Speed=95),
        'TOGEPI_OMELETTE': dict(HP=50, Attack=55, Defense=65, SpAttack=40, SpDefense=65, Speed=20),
        'TOGETIC_OMELETTE': dict(HP=75, Attack=90, Defense=85, SpAttack=80, SpDefense=105, Speed=40),
        'DELIBIRD_SANTA': dict(Attack=85, SpAttack=95, Speed=100),
    }
    if base.startswith('CASTFORM_'):
        overrides[name] = dict(HP=80, Attack=50, Defense=80, SpAttack=105, SpDefense=80, Speed=95)
    if name in overrides:
        stats = overrides[name]
        for stat, value in stats.items():
            block, n = re.subn(rf'\.base{stat}\s*= .*', f'.base{stat} = {value},', block)
            assert n == 1
    forms.append(f'    [SPECIES_{name}] =' + block.rstrip())
    forms.append(f'        .abilities = {{ ABILITY_{ability} }},')
    if base.startswith('CASTFORM_'):
        forms.append('        .formSpeciesIdTable = sClimateSpecies,')
        forms.append('        .formChangeTable = sClimateChanges,')
    else:
        forms.append(f'        .formSpeciesIdTable = (const u16[]){{ SPECIES_{base}, SPECIES_{name}, FORM_SPECIES_END }},')
    if evolution:
        forms.append(f'        .evolutions = EVOLUTION({{{evolution}}}),')
    forms.append('    },')
(out / 'forms.inc').write_text('\n'.join(forms) + '\n')
