# FluoroLeaf · software checks

15 December 2026 · Stage: Concept (TRL 2). These are software checks on synthetic data, not a hardware or field result.

**Tested function** — Two-processor fluorescence logger. All inputs are synthetic.

## Result

5 automated tests passed. A synthetic black blank and a known trace produced a corrected ratio of 0.800. The analyzer withheld ratios on saturation, capture loss and invalid signals. The desktop build runs the actual setup and loop functions with synthetic peripheral responses and a virtual clock. Hardware throughput, analog behavior and board toolchain compatibility remain unverified.

## Repeat the run

Run from this project directory using Python 3.13 and pytest. Use NumPy for sensor models and signal simulations, Pillow for AquaGreen, Node.js for browser parity and Drumline, and a C++17 compiler for firmware replay. The combined package includes the tested versions.

```
python -m pytest -q
python sim/host/replay.py synthetic
```

## Evidence still needed

Compare timing, optical leakage and saturation against an independent fluorometer.

Base revision before this release: [5fd3eadc39](https://github.com/oasisagritech/oasis-fluoroleaf/commit/5fd3eadc39491e9067618a639efaeee20694f89a). See [test log](software-evidence/run.txt).
