from pathlib import Path
from urllib.request import urlopen
import re

header = Path("src/data/pokemon/tutor_learnsets.h")
backup = header.with_suffix(".h.bak")

source_url = "https://raw.githubusercontent.com/pret/pokeemerald/master/src/data/pokemon/tutor_learnsets.h"

allowed = {
    "MEGA_PUNCH", "SWORDS_DANCE", "MEGA_KICK",
    "BODY_SLAM", "DOUBLE_EDGE", "COUNTER",
    "SEISMIC_TOSS", "MIMIC", "METRONOME",
    "SOFT_BOILED", "DREAM_EATER", "THUNDER_WAVE",
    "EXPLOSION", "ROCK_SLIDE", "SUBSTITUTE",
    "DYNAMIC_PUNCH", "ROLLOUT", "PSYCH_UP",
    "SNORE", "ICY_WIND", "ENDURE", "MUD_SLAP",
    "ICE_PUNCH", "SWAGGER", "SLEEP_TALK", "SWIFT",
    "DEFENSE_CURL", "THUNDER_PUNCH", "FIRE_PUNCH",
    "FURY_CUTTER",
}

local = header.read_text()
start = re.search(r"static const u32 sTutorLearnsets\[\]\s*=", local)

if not start:
    start = re.search(r"static const u16 sTutorLearnsets\[\]\s*=", local)

if not start:
    raise SystemExit("Could not find sTutorLearnsets in the FireRed header.")

emerald = urlopen(source_url).read().decode()

table = re.search(
    r"static const u32 sTutorLearnsets\[\]\s*=\s*\{(.*?)\n\};",
    emerald,
    re.S
)

if not table:
    raise SystemExit("Could not find Emerald's tutor compatibility table.")

entries = re.findall(
    r"\[(SPECIES_[A-Z0-9_]+)\]\s*=\s*\((.*?)\),",
    table.group(1),
    re.S
)

if len(entries) < 300:
    raise SystemExit(f"Unexpectedly few species found: {len(entries)}")

output = ["static const u32 sTutorLearnsets[] =", "{"]

for species, expression in entries:
    moves = [
        move for move in re.findall(r"TUTOR\(MOVE_([A-Z0-9_]+)\)", expression)
        if move in allowed
    ]

    if moves:
        output.append(f"    [{species}] = " + "\n        | ".join(
            f"TUTOR(MOVE_{move})" for move in moves
        ) + ",")
    else:
        output.append(f"    [{species}] = 0,")

output.append("};")

backup.write_text(local)
header.write_text(local[:start.start()] + "\n".join(output) + "\n")

print(f"Generated {len(entries)} Emerald species entries.")
print(f"Included {len(allowed)} tutor moves.")
print(f"Backup: {backup}")
