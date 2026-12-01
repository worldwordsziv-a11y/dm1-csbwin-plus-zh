from pathlib import Path
import re

work = Path(__file__).resolve().parent
old = work / "DM-CSBwin-ZH/locale"
upstream = work / "csb-plus/locale"
target = work / "plus-runtime/locale"
target.mkdir(parents=True, exist_ok=True)
read = lambda path: path.read_text(encoding="utf-8-sig").splitlines()
old_keys, old_values = read(old / "orig.po"), read(old / "zh-CN.po")
cn = dict(zip(old_keys, old_values))
extras = dict(line.split("\t", 1) for line in read(work / "plus_zh.tsv") if line)
for key, value in extras.items():
    placeholders = r"%(?:[-+\d.]*[a-zA-Z]|%)"
    assert re.findall(placeholders, key) == re.findall(placeholders, value), key
cn.update(extras)
base = read(upstream / "orig.po")
added = list(dict.fromkeys(key for key in old_keys + list(extras)
                           if key and not key.startswith("#") and key not in base))
keys = base + ["# Chinese localization and Plus controls"] + added
for name, values in (("orig.po", keys), ("zh-CN.po", [cn.get(key, key) for key in keys])):
    (target / name).write_bytes(("\n".join(values) + "\n").encode("utf-8"))
glyphs = {ord(c) for value in cn.values() for c in value if ord(c) >= 0x3000}
(work / "plus-glyphs.txt").write_text("\n".join(map(str, sorted(glyphs))) + "\n", encoding="ascii")
print(f"{sum(key in cn and key != cn[key] for key in keys)} localized catalog rows")
