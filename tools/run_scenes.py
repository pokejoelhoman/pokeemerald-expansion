"""Pack the existing FireRed, Emerald and staged Heart & Soul maps as full field backdrops."""
import csv
import json
import struct
from functools import cache
from pathlib import Path

from PIL import Image

JOHTO = Path('../Johto Assets/Collection')
OUTPUT = Path('graphics/run/scenes')
# Boss, layout, focus tile, south-facing object(s).
SCENES = """
BROCK PewterCity_Gym 6 5 brock
MISTY CeruleanCity_Gym 8 6 misty
SURGE VermilionCity_Gym 5 2 lt_surge
ERIKA CeladonCity_Gym 6 4 erika
KOGA FuchsiaCity_Gym 7 13 koga
SABRINA SaffronCity_Gym 14 11 sabrina
BLAINE CinnabarIsland_Gym 5 4 blaine
VIRIDIAN ViridianCity_Gym 2 2 giovanni
HIDEOUT RocketHideout_B4F 19 5 giovanni
SILPH SilphCo_11F 6 11 giovanni
ANNE SSAnne_2F_Corridor 23 11 blue
BLUE_SILPH SilphCo_7F 3 6 blue
LORELEI PokemonLeague_LoreleisRoom 6 5 lorelei
BRUNO PokemonLeague_BrunosRoom 6 5 bruno
AGATHA PokemonLeague_AgathasRoom 6 5 agatha
LANCE PokemonLeague_LancesRoom 6 8 lance
KOICHI SaffronCity_Dojo 6 5 black_belt_frlg
SLEEPER Route12 14 70 @snorlax
GHOST_BOSS PokemonTower_6F 12 5 @marowak
PROF_OAK PalletTown_ProfessorOaksLab 6 3 prof_oak
ACE_M ViridianCity_Gym 2 2 cooltrainer_m
ACE_F CeladonCity_Gym 6 4 cooltrainer_f
BIRDS SeafoamIslands_B4F 9 2 @zapdos @articuno @moltres
CHAMPION PokemonLeague_ChampionsRoom 6 8 blue
FINAL_BOSS CeruleanCave_B1F 7 12 @mewtwo
JB_FALKNER VioletCity_Gym 9 4 falkner
JB_BUGSY AzaleaTown_Gym 11 6 bugsy
JB_WHITNEY GoldenrodCity_Gym 15 8 whitney
JB_MORTY EcruteakCity_Gym 4 4 morty
JB_CHUCK CianwoodGym 10 2 chuck
JB_JASMINE OlivineCity_Gym 8 4 jasmine
JB_PRYCE MahoganyTown_Gym 12 4 pryce
JB_CLAIR BlackthornCity_Gym 20 5 clair
JB_WILL PokemonLeague_WillsRoom 6 6 will
JB_KOGA PokemonLeague_KogasRoom 6 6 koga
JB_BRUNO PokemonLeague_BrunosRoom 6 6 bruno
JB_KAREN PokemonLeague_KarensRoom 6 6 karen
JB_ARCHER GoldenrodCity_RadioTower_5F 25 12 archer
JB_ARIANA RocketHideout_B2F 14 21 ariana
JB_PROTON SlowpokeWell_B1F 14 3 proton
JB_PETREL GoldenrodCity_UndergroundSwitches 15 3 petrel
JB_EUSINE BurnedTower_1F 15 19 eusine
JB_KIMONO_GIRLS EcruteakCity_Theater 10 3 kimono kimono kimono kimono kimono
JB_SUDOWOODO Route36 39 19 @sudowoodo
JB_RED_GYARADOS LakeOfRage 33 33 @gyarados
JB_SILVER VictoryRoadKanto_1F 19 11 silver
JG_LANCE PokemonLeague_ChampionsRoom 6 8 lance
JG_TOWERS TinTower_RoofDay 10 10 @lugia @ho_oh
JG_RED MtSilver_SummitDay 10 6 red_normal
JANINE FuchsiaCity_Gym 7 13 janine
BLUE_GYM ViridianCity_Gym 2 2 blue
HB_ROXANNE RustboroCity_Gym 5 2 gym_leaders/roxanne
HB_BRAWLY DewfordTown_Gym 4 3 gym_leaders/brawly
HB_WATTSON MauvilleCity_Gym 5 2 gym_leaders/wattson
HB_FLANNERY LavaridgeTown_Gym_1F 13 9 gym_leaders/flannery
HB_NORMAN PetalburgCity_Gym 4 2 gym_leaders/norman
HB_WINONA FortreeCity_Gym 15 2 gym_leaders/winona
HB_TATE_LIZA MossdeepCity_Gym 23 7 gym_leaders/tate gym_leaders/liza
HB_JUAN SootopolisCity_Gym_1F 8 2 gym_leaders/juan
HB_SIDNEY EverGrandeCity_SidneysRoom 6 5 elite_four/sidney
HB_PHOEBE EverGrandeCity_PhoebesRoom 6 5 elite_four/phoebe
HB_GLACIA EverGrandeCity_GlaciasRoom 6 5 elite_four/glacia
HB_DRAKE EverGrandeCity_DrakesRoom 6 5 elite_four/drake
HB_MAXIE MagmaHideout_4F 16 21 team_magma/maxie
HB_ARCHIE SeafloorCavern_Room9 17 42 team_aqua/archie
HB_MAGMA_ADMINS MossdeepCity_SpaceCenter_2F 11 3 team_magma/magma_member_f team_magma/magma_member_m
HB_AQUA_ADMINS AquaHideout_B2F 26 19 team_aqua/aqua_member_f team_aqua/aqua_member_m
HB_MAY Route110 34 54 may/walking
HB_WALLY VictoryRoad_1F 31 9 wally
HB_WINSTRATES Route111 13 115 expert_f pokefan_f cooltrainer_m pokefan_m lass
HB_KECLEON Route120 27 2 @kecleon
HG_BRANDON BattleFrontier_BattlePyramidTop 17 7 frontier_brains/brandon
HG_WALLACE EverGrandeCity_ChampionsRoom 6 5 wallace
HG_DEOXYS BirthIsland_Exterior 15 12 @deoxys
HG_WEATHER SootopolisCity 31 34 @groudon @kyogre
HG_STEVEN MeteorFalls_StevensCave 19 3 steven
HG_RAYQUAZA SkyPillar_Top 14 7 @rayquaza
"""


def rgb555(rgb):
    r, g, b = rgb
    return (r >> 3) | (g >> 3) << 5 | (b >> 3) << 10


def palette(path):
    return [rgb555(map(int, line.split())) for line in path.read_text().splitlines()[3:19]]


def key(name):
    return name.lower().replace('_', '').removeprefix('gtileset').removesuffix('frlg')


@cache
def tileset(root, kind, name, emerald=False):
    folder = next(p for p in (root / 'data/tilesets' / kind).iterdir()
                  if key(p.name) == key(name) and (root == JOHTO or p.name.endswith('_frlg') != emerald))
    blocks = (folder / "metatiles.bin").read_bytes()
    if name == "gTileset_SilphCo":
        folder = folder.with_name("condominiums_frlg")
    tiles = Image.open(folder / 'tiles.png')
    colors = [palette(folder / f'palettes/{i:02}.pal') for i in range(13)]
    return tiles, blocks, colors


def word(data, index):
    return struct.unpack_from('<H', data, index * 2)[0]


def render(root, layout, cx, cy, emerald=False):
    width, primary, secondary, path = layout
    sets = tileset(root, 'primary', primary, emerald), tileset(root, 'secondary', secondary, emerald)
    split, palettes = (512, 6) if emerald else (640, 7)
    grid = (root / path).read_bytes()
    frame = [[0] * 240 for _ in range(232)]
    for y, row in enumerate(frame):
        for x in range(240):
            mx, my = x + cx * 16 - 112, y + cy * 16 - 80
            if not 0 <= mx // 16 < width or not 0 <= my // 16 < len(grid) // (2 * width):
                continue
            block = word(grid, my // 16 * width + mx // 16) & 1023
            offset = (block % split) * 8 + (mx // 8 % 2) + (my // 8 % 2) * 2
            for layer in (4, 0):
                code = word(sets[block >= split][1], offset + layer)
                tile, bank = code & 1023, code >> 12
                tiles = sets[tile >= split][0]
                index = tile % split * 8
                u = index % tiles.width + (mx % 8 ^ (7 if code & 1024 else 0))
                v = index // tiles.width * 8 + (my % 8 ^ (7 if code & 2048 else 0))
                color = tiles.getpixel((u, v))
                if color or not layer:
                    row[x] = sets[bank >= palettes][2][bank][color]
                    break
    return frame


def actor(frame, root, name, center, top=68):
    folder = root / 'graphics/object_events/pics/people'
    if name.startswith('@'):
        path = Path('graphics/pokemon') / name[1:] / 'overworld.png'
        pal = path.with_name('overworld_shiny.pal' if name == '@gyarados' else 'overworld_normal.pal')
    elif root == JOHTO:
        path = next(folder.glob(f'*/{name}_hns.png'))
        pal = root / f'graphics/object_events/palettes/{name}_hns.pal'
    else:
        path = folder / (name + '.png')
        pal = path.with_suffix('.pal')
    sprite = Image.open(path)
    rgb = sprite.convert('RGBA').convert('RGB')
    colors = palette(pal) if pal.exists() else None
    width = sprite.height if name.startswith('@') else 16
    for y in range(sprite.height):
        for x in range(width):
            i = sprite.getpixel((x, y))
            if i:
                frame[y + top][center - width // 2 + x] = colors[i] if colors else rgb555(rgb.getpixel((x, y)))


def distance(a, b):
    return sum((((a >> i) & 31) - ((b >> i) & 31)) ** 2 for i in (0, 5, 10))


def pack(frame):
    # One transparent entry per bank. Keep palettes 11-15 free for the UI.
    tiles = [[row[x + i] for row in frame[y:y + 8] for i in range(8)]
             for y in range(0, len(frame), 8) for x in range(0, 240, 8)]
    banks = []
    for tile in sorted(tiles, key=lambda t: len(set(t)), reverse=True):
        colors = set(tile)
        while len(colors) > 15:
            a, b = min(((a, b) for a in colors for b in colors if a != b),
                       key=lambda pair: distance(*pair) * tile.count(pair[0]))
            tile[:] = [b if c == a else c for c in tile]
            colors.remove(a)
        if any(colors <= b for b in banks):
            continue
        best = min(banks, key=lambda b: len(b | colors), default=set())
        if best and len(best | colors) <= 15:
            best.update(colors)
        else:
            if len(banks) == 10:
                bank = min(banks, key=lambda b: sum(min(distance(c, d) for d in b) for c in colors))
                tile[:] = [min(bank, key=lambda d: distance(c, d)) for c in tile]
            else:
                banks.append(colors)
    assert len(banks) <= 10 and max(map(len, banks)) <= 15, list(map(len, banks))
    banks = [sorted(b) for b in banks]
    data = bytearray(320)
    for i, bank in enumerate(banks):
        struct.pack_into(f'<{len(bank)}H', data, i * 32 + 2, *bank)
    unique = {}
    for tile in tiles:
        bank = next(j for j, b in enumerate(banks) if set(tile).issubset(b))
        indices = [banks[bank].index(c) + 1 for c in tile]
        block = bytes(a | b << 4 for a, b in zip(indices[::2], indices[1::2]))
        index = unique.setdefault(block, len(unique))
        data.extend(struct.pack('<H', (bank + 1) << 12 | (1 + index)))
    assert len(unique) < 512  # Reserve tile 0 for the transparent field layers.
    return data + bytes(32) + b''.join(unique)


def main():
    layouts = {Path(a['blockdata_filepath']).parent.name:
               (a['width'], a['primary_tileset'], a['secondary_tileset'], a['blockdata_filepath'])
               for a in json.loads(Path('data/layouts/layouts.json').read_text())['layouts']}
    with (JOHTO.parent / 'Regional layouts.csv').open() as f:
        for _, w, _, p, s, path, _ in csv.reader(list(f)[1:]):
            layouts[Path(path).parent.name] = int(w), p, s, path
    OUTPUT.mkdir(parents=True, exist_ok=True)
    frame = render(Path('.'), layouts['LittlerootTown_ProfessorBirchsLab'], 6, 4, emerald=True)
    actor(frame, Path('.'), 'prof_birch', 120)
    (OUTPUT / 'birch_lab.bin').write_bytes(pack(frame))
    for line in SCENES.strip().splitlines():
        boss, name, x, y, *people = line.split()
        root, suffix = (JOHTO, '_hns') if boss.startswith(('JB_', 'JG_')) else (Path('.'), '_Frlg')
        emerald = boss.startswith(('HB_', 'HG_'))
        frame = render(root, layouts[name if emerald else name + suffix], int(x), int(y), emerald)
        for i, person in enumerate(people):
            # Hand-place groups on walkable tiles. Keep tall sprites clear of
            # the player at (120, 50) and the menu below the scene.
            spacing = 36 if len(people) == 2 else 16
            center = 120 + (2 * i + 1 - len(people)) * spacing
            top = 68
            if boss == 'HB_TATE_LIZA':
                center = 120 + i * 16
            elif boss in ('HB_MAGMA_ADMINS', 'HB_AQUA_ADMINS'):
                center = 104 + 32 * i
            elif boss == 'HB_WINSTRATES':
                center = 80 + 20 * i
            elif boss == 'HG_WEATHER':
                center = 70 + 136 * i
                top = 56
            elif boss == 'HG_RAYQUAZA':
                center, top = 88, 53
            actor(frame, JOHTO if boss in ('JANINE', 'BLUE_GYM') else root, person, center, top)
        (OUTPUT / (boss.lower() + '.bin')).write_bytes(pack(frame))


if __name__ == '__main__':
    main()
