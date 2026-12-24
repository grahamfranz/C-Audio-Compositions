# C-Audio-Compositions

An album of compositions written as C programs. Each program computes every
sample directly and writes the result to a WAV file. There is no audio library,
synth, or DAW involved; the only dependencies are the C standard library and
`libm`.

This is a work in progress. The goal is a full album, and tracks are added here
as they are finished.

## Tracks

| # | Track | Source | Description |
|---|-------|--------|-------------|
| 1 | manysines | [`manysines.c`](manysines.c) | Stacked sine partials at random frequencies, each with its own slow amplitude LFO. The partials are re-drawn at a fixed interval. Stereo, with independent partials per channel. |
| 2 | treebeats | [`treebeats.c`](treebeats.c) | Linear drum patterns, one voice per step. Each bar branches from the last by picking a rhythm ranked by similarity. The snare and hat are built from Costas-style number sequences. Stereo. |

Rendered audio is attached to the [Releases](https://github.com/grahamfranz/C-Audio-Compositions/releases) page. WAV files are not kept in the repository.

## Building and running

Each track is a single C file:

```sh
gcc -O2 -o manysines manysines.c -lm
./manysines
```

This writes `manysines.wav` (44.1 kHz, 16-bit, stereo) to the current
directory.

Tracks take optional arguments that change the result. Run a program with
`--help` to list them.

## Starting a new track

[`template.c`](template.c) is the starting point: it writes a WAV header and
loops over every sample, with a single 440 Hz sine as the example signal.
Replace the signal code and change the output filename.

## License

CC0 1.0. See [`LICENSE`](LICENSE).
