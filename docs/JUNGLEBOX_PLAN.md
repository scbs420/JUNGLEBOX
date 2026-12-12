# JUNGLEBOX development plan

**Status:** architecture and feasibility stage. This document does not claim that JUNGLEBOX firmware features have been implemented or hardware-tested.

## Project goal

Develop JUNGLEBOX as an FM-1 performance instrument derived from CHOPPAH, while preserving the upstream project and the ability to return to stock firmware.

The target instrument has six playable parts:

1. **BREAKS** — break playback, slicing, rearrangement, gating and break selection.
2. **DRUMS** — sample-based kick, snare, hats and percussion.
3. **BASS** — a lightweight monophonic synth voice.
4. **PAD** — a sustained polyphonic or constrained-voice synth layer.
5. **PLUCK** — a short-decay melodic synth voice.
6. **ATMOS** — sample-based textures and/or a lightweight sustained voice.

Each part needs its own level, pan where practical, mute/solo and send amount. The parts feed a shared effects bus and then the master output.

## Shared effects bus

The intended shared bus includes distortion/crunch, phaser, flanger, bitcrusher/sample-rate reduction, and low-pass, high-pass and band-pass filtering.

The first implementation should use a small selectable effect chain with bounded CPU and memory use. It should not assume that every effect can run simultaneously until measurements on the target device prove that safe.

## Audio architecture proposal

Keep the existing CHOPPAH break engine intact initially. Add a mixer layer around independent part renderers:

    part renderer -> part level/pan -> send tap -> dry mix

The shared send path is:

    sum of part sends -> shared FX chain -> return level -> master mix

The implementation must avoid dynamic allocation in the real-time audio callback. Buffers should be statically sized or allocated during initialization from the platform's approved pool. DSP must process the existing audio block size and sample format.

## Hardware and engineering constraints

The FM-1 target is resource-constrained. The existing project documents a JieLi AC791N/WL82 target, 44.1 kHz stereo output and 256-frame audio blocks, with tight application flash and RAM budgets. Those figures must be rechecked against the current build before adding DSP.

Important rules:
- Do not overwrite the stock firmware during development.
- Do not flash an experimental image until it builds, passes host tests and has a verified recovery path.
- Host simulation is useful but does not prove timing or stability on the physical FM-1.
- Measure worst-case render time, memory use and audio underruns after each DSP milestone.
- Keep new features behind compile-time or runtime switches until stable.

## Proposed implementation milestones

### 0. Baseline and safety
- Record the exact upstream commit used as the baseline.
- Build and run the existing host tests before modifying DSP.
- Confirm the current build toolchain and recovery procedure.
- Keep the original CHOPPAH main branch untouched.

### 1. JUNGLEBOX scaffolding
- Add a JUNGLEBOX identity/configuration layer on a dedicated development branch.
- Add a documented six-part mixer data model.
- Add host tests for routing, levels, mute/solo and send amounts.

### 2. Mixer and routing
- Implement six logical part channels.
- Preserve the current break engine as the BREAKS channel.
- Add per-part gain and send controls.
- Verify routing and clipping behaviour with deterministic host tests.

### 3. Shared effects bus
- Add the send summing and return path.
- Implement and test one effect at a time.
- Profile CPU and memory before enabling combinations.

### 4. Additional sound sources
- Add DRUMS sample playback using the existing sample infrastructure where practical.
- Prototype BASS, PAD and PLUCK voices separately on the host first.
- Decide whether ATMOS is sample-based, synthesized, or both after resource profiling.
- Do not assume a desktop-style multi-voice synthesizer will fit the FM-1.

### 5. Break performance
- Add a tempo-synchronised gate with safe parameter limits.
- Expand the break bank only after checking flash layout, sample format and licensing.
- Test slice changes and gate transitions for clicks and timing faults.

### 6. Device validation
- Build the firmware image.
- Test on hardware at increasing load.
- Check audio stability, MIDI, controls, storage safety and recovery.
- Publish a release only after the physical-device acceptance checklist passes.

## Immediate next engineering task

Inspect the existing audio render path, mixer implementation, sample player and effects chain. Then define the smallest testable change: six-channel routing with the existing BREAKS engine as the only active source. This isolates mixer correctness before adding synthesizers or more effects.

## Licensing and attribution

JUNGLEBOX is a derivative project. Preserve the upstream MPL-2.0 notices and required source notices. Review the licence and bundled sample rights before redistributing modified firmware or sound banks.