"""Derive the GC spectator receiver from the Voice Volume Slider Dev project."""

import argparse
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUTPUT = ROOT / "Sounds/VON/GC_Spectator.acp"
LEAD_MS = 210
DIRECT_SEND = """      ConnectionClass "22546:65" {
       id 22546
       port 65
      }
"""


def receiver(source):
    # Native radio reception includes a parallel proximity send for players
    # in the field. A monitored call must honor the receiver's filter, ear
    # and mute. Bystanders still get VON_DIRECT through the original shader.
    marker = '   name "VON_RADIO"\n'
    if source.count(marker) != 1:
        raise ValueError("Expected one Slider radio event")
    before, after = source.split(marker)
    event, end, rest = after.partition("\n  }")
    if ('SoundClass "27657"' not in before.split("\n  }")[-1] or "delayTime" in event
            or not end or event.count(DIRECT_SEND) != 1 or 'ConnectionClass "46098:65"' not in event
            or 'id 22546\n   name "Shader Direct"' not in source
            or 'id 46098\n   name "Shader Radio"' not in source):
        raise ValueError("Review the updated Slider radio event before generating")
    return before + marker + f"   delayTime {LEAD_MS}\n" + event.replace(DIRECT_SEND, "") + end + rest


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--slider", type=Path, default=ROOT.parent / "Voice-Volume-Slider")
    parser.add_argument("--write", action="store_true", help="regenerate the checked-in receiver")
    args = parser.parse_args()
    source = args.slider / "sounds/VON/GRAY_Slider.acp"
    expected = receiver(source.read_text(encoding="utf-8"))
    if args.write:
        OUTPUT.write_text(expected, encoding="utf-8", newline="\n")
    if not OUTPUT.is_file() or OUTPUT.read_text(encoding="utf-8") != expected:
        parser.error("Outdated spectator audio. Review the Slider changes and rerun with --write")
    print(f"Verified {source.name} variant with isolated radio and {LEAD_MS} ms prebuffer")


if __name__ == "__main__":
    main()
