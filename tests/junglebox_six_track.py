#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
"""Render JUNGLEBOX through the real app, from front-panel input to stereo PCM."""

from array import array
from math import sqrt
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory
import wave

ROOT = Path(__file__).resolve().parents[1]
HOST = ROOT / "app/build/host/choppah_host"
TRACKS = ("breaks", "drums", "bass", "pad", "pluck", "atmosphere")
SECONDS = 60  # The seeded atmosphere pattern has sparse, evolving triggers.


def check(ok, message):
    if not ok:
        raise SystemExit(message)


def render(folder, tracks, wet):
    folder.mkdir()
    # Same clock and seed for each case. Slots 2–6 are empty on a fresh boot.
    # Put CRUNCH in slot 1; change only its effect mix for the dry control.
    script = [
        "wait 2600",
        "tap FX",
        "wait 200",
        "turn PRESET 2 10",
        "wait 200",
        "expect fx_focus 0",
        "expect fx1_type 2",
        "expect fx_on 1",
        "turn K2 30 10",
        f"turn K4 {50 if wet else -50} 10",
        "wait 200",
        f"expect fx1_mix {127 if wet else 0}",
        "tap LFO",
        "wait 150",
        "expect mpage 0",
        f"turn K1 {50 if 'breaks' in tracks else -50} 10",
        "tap LFO",
        "tap LFO",
        "tap LFO",
        "wait 150",
        "expect mpage 3",
    ]
    for idx, name in enumerate(TRACKS[1:]):
        if idx:
            script.append("turn SELECT 1 10")
        # Full wet, slot 1 for every synth track. Breaks retain CHOPPAH's route.
        script += ["turn K2 50 10", "turn K3 -5 10",
                   f"turn K4 {-1 if name in tracks else 1} 10"]
    script += [
        "tap PLAY",
        "wait 500",
        "expect playing 1",
        "wav render.wav",
        f"wait {1000 * SECONDS}",
        "wavstop",
    ]
    scenario = folder / "scenario.txt"
    scenario.write_text("\n".join(script) + "\n", encoding="ascii")
    run = subprocess.run([str(HOST), str(scenario), str(folder)], cwd=ROOT,
                         text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    check(run.returncode == 0, f"{folder.name}: simulator failed\n{run.stdout}")
    with wave.open(str(folder / "render.wav"), "rb") as wav:
        frames = wav.getnframes()
        check((wav.getnchannels(), wav.getsampwidth(), wav.getframerate()) ==
              (2, 2, 44100), f"{folder.name}: unexpected PCM format")
        # The simulator writes complete audio blocks, not exact milliseconds.
        check(abs(frames - SECONDS * 44100) <= 512,
              f"{folder.name}: incomplete render ({frames} frames)")
        pcm = array("h")
        pcm.frombytes(wav.readframes(frames))
        check(len(pcm) == 2 * frames, f"{folder.name}: truncated WAV")
        if sys.byteorder == "big":
            pcm.byteswap()
    return pcm


def rms(pcm):
    return sqrt(sum(x * x for x in pcm) / len(pcm))


def difference(a, b):
    check(len(a) == len(b), "Unequal render lengths")
    return sqrt(sum((x - y) ** 2 for x, y in zip(a, b)) / len(a))


def main():
    check(HOST.is_file(), "Build the simulator first: ./build.sh --host")
    with TemporaryDirectory(prefix="junglebox-six-track-") as temp:
        out = Path(temp)
        muted = render(out / "muted", (), True)
        noise = rms(muted)
        print(f"muted: RMS {noise:.2f} PCM counts")
        check(noise <= 1, "Muted control is not silent")
        for name, tracks in [("all six", TRACKS)] + [(t, (t,)) for t in TRACKS]:
            key = name.replace(" ", "-")
            dry = render(out / f"{key}-dry", tracks, False)
            wet = render(out / f"{key}-wet", tracks, True)
            a, b = rms(dry), rms(wet)
            delta = difference(dry, wet)
            print(f"{name}: dry RMS {a:.2f}, wet RMS {b:.2f}, FX delta {delta:.2f}")
            check(min(a, b) > max(4, 10 * noise), f"{name}: missing audio")
            check(delta > max(2, a * 0.01), f"{name}: slot 1 did not affect audio")
            for mode, pcm in (("dry", dry), ("wet", wet)):
                check(min(pcm) > -32768 and max(pcm) < 32767,
                      f"{name} {mode}: PCM clipping")
            if tracks == TRACKS:
                full_mix = wet
            elif name == "breaks":
                check(difference(full_mix, wet) > 10,
                      "Full mix did not change when the five new tracks joined the break")
    print("JUNGLEBOX: all six simulator tracks reach shared CRUNCH without clipping.")


if __name__ == "__main__":
    main()
