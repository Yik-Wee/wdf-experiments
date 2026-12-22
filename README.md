# WDF Experiments
This repo is for me to learn and experiment with Wave Digital Filters (WDFs).

## Structure
My WDF library is in `wdf/` and the experiments are in `experiments/`.

Third party libraries are in `third_party/`. Currently only miniaudio is used for audio playback during testing (in `experiments/`).

## Building
This project uses cmake.

1. Configure the project
  ```
  cmake -S . -B build
  ```
2. Build the project
  ```
  cmake --build build --target <tgt>
  ```
  Replacing tgt with the name of the experiment (e.g. `rc_filter`).

## References
- Kurt James Werner's PhD thesis, [Virtual analog modeling of audio circuitry using wave digital filters](https://purl.stanford.edu/jy057cz8322)
