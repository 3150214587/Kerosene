"""Validate Kerosene locale files. Written by xuanwoa (https://github.com/xuanwoa), pull request #15.

Usage: python tools/validate_locales.py [locale-directory]
"""
from pathlib import Path
import re
import sys

# A literal percent followed by a word beginning with a conversion letter (for example
# "100% is") is not a printf placeholder. The source uses the common numeric flags, so
# omitting the space flag also avoids treating that prose as "% i".
FORMAT = re.compile(r"%(?:%|[-+#0]*(?:[0-9]*|\*)(?:\.(?:[0-9]*|\*))?(?:ll|l|z)?[diuoxXfFeEgGcs])")
PERCENT_N = re.compile(r"%[-+ #0-9.*hlLzjtI]*n")
# As in i18n.cpp, a label such as "20%off" can be translated without a conversion.
COMPACT_PERCENT = re.compile(r"(?<=[0-9])%[diuoxXfFeEgGcs](?=[a-zA-Z])")


def read(path: Path):
    values = {}
    duplicates = []
    for line_no, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith(("#", ";", "[")):
            continue
        if "=" not in raw:
            continue
        key, value = raw.split("=", 1)
        key = key.strip()
        if key in values:
            duplicates.append((key, line_no))
        values[key] = value
    return values, duplicates


def main() -> int:
    folder = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).parents[1] / "data" / "locales"
    english, en_dupes = read(folder / "en-US.ini")
    errors = [f"duplicate English key: {key} (line {line})" for key, line in en_dupes]
    # Every locale file beside en-US.ini (0.11.0: zh-CN, fr-FR, de-DE, es-MX, pt-BR, ru-RU, tr-TR; 0.12.1: pl-PL).
    for name in sorted(p.name for p in folder.glob("*.ini") if p.name != "en-US.ini"):
        values, duplicates = read(folder / name)
        unknown = [key for key in values if key not in english]
        if unknown:
            print(f"note: {name}: {len(unknown)} key(s) not in en-US.ini (no longer used, or a %-free text added "
                  f"without its English key), e.g. {unknown[0]}")
        errors.extend(f"duplicate {name} key: {key} (line {line})" for key, line in duplicates)
        for key, source in english.items():
            if not key.startswith("text.") or key not in values:
                continue
            value = values[key]
            specs = FORMAT.findall(value)
            mismatch = FORMAT.findall(source) != specs
            label = mismatch and not specs and not FORMAT.search(COMPACT_PERCENT.sub("", source))
            if PERCENT_N.search(value.replace("%%", "")) or (mismatch and not label):
                errors.append(f"format mismatch in {name}: {source!r} -> {values[key]!r}")
            elif label:
                print(f"note: {name}: {key} accepted for display only; printf uses English")
    if errors:
        for error in errors:
            print(error, file=sys.stderr)
        return 1
    print(f"OK: {len(english)} English keys; locale files have valid format placeholders")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
