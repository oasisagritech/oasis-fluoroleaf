# FluoroLeaf · Clip-On Chlorophyll Fluorescence Stress Meter

**Concept (TRL 2)** · Two-processor fluorescence logger: software checked on synthetic data only ([checks and limits](SOFTWARE-EVIDENCE.md)). No physical build, real data or field trial yet.

Crops & Water · Plant Bio-Signals & Physiology · Concept

Stage: Concept (TRL 2). Literature basis, parts list and test protocol published; next milestone is a bench build.

A dark clip records how chlorophyll fluorescence rises after a strong blue light is switched on. A comparison with a reference fluorometer tests whether stressed leaves show a change before visible yellowing.

[Project page](https://oasisagritech.org/products/fluoroleaf/) · [Orchard study](https://oasisagritech.org/studies/orchard-plant-signals/)

## Measurement and evidence

A dark-adapted leaf shows a low fluorescence (Fo) in the first instants of a strong light and a higher peak (Fm) within a fraction of a second, as photosystem II reaction centres close (the Kautsky induction). Maximum PSII efficiency is estimated as (Fm−Fo)/Fm. This design uses continuous excitation: one strong blue LED is switched on fast and the amplifier is sampled at 100 kS/s. A low value has many causes. A 3–5 day lead over yellowing, including in naturally diseased leaves, requires prospective measurement. [Kalaji et al., Frequently asked questions about in vivo chlorophyll fluorescence](https://doi.org/10.1007/s11120-014-0024-6)

## Paired measurements

[Canopy Spectrum](https://github.com/oasisagritech/oasis-canopy-spectrum) records ambient red to far-red light and [SalinityEye](https://github.com/oasisagritech/oasis-salinityeye) records salinity at the root zone. [Leaf Headspace](https://github.com/oasisagritech/oasis-leaf-headspace) provides a paired headspace response on naturally symptomatic plants. Confirm disease independently before using a diagnostic label. Paired kit readings are covariates. Use the independent references below for validation.

## Parts and cost

Owner target / estimated from common parts, bench check pending. Target $40–70 USD. Itemized planning estimate $60 per node, excluding freight, tax, reference meters used only for validation and paired Oasis kits. Local quotes and component characterization are pending.

| Part | Spec/Model | Qty | Est. unit USD | Sourcing notes |
| --- | --- | --- | --- | --- |
| Logger | ESP32-S3 DevKitC-1 | 1 | 8 | Choose a board with the named pins exposed |
| Storage | 3.3 V SPI microSD socket and 16 GB FAT32 card | 1 | 5 | Use a non-level-shifting socket |
| Clock | DS3231 and matching backup cell | 1 | 3 | 3.3 V pull-ups; use a non-charging holder for a primary cell |
| Housing | Shaded gasketed box with glands, wire, connectors and passives | 1 | 5 | Local electrical supplier; check sealing after drilling |
| Power | Regulated 5 V USB battery pack and lead | 1 | 7 | Check run time and always-on output under the real load |
| Optics | 685 nm long-pass filter with measured blue rejection | 1 | 14 | Small optical offcut; check the transmission curve; may cost more |
| Emitter | 450 nm 1 W LED on a heat sink | 1 | 3 | LED supplier |
| LED switch | AO3400A MOSFET, 5.6 Ω 1 W resistor, 100 Ω and 100 kΩ, 470 µF | 1 | 2 | Fast switching; no slow constant-current driver |
| Receiver | BPW34, OPA320, precision resistors, feedback capacitor | 1 | 4 | Electronics supplier |
| Sampler | Raspberry Pi Pico (RP2040) | 1 | 5 | Standard Pico |
| Clip | Black ASA jaw, sliding dark shutter, opaque gasket | 1 | 3 | Print locally |
| Field trigger | Normally open momentary switch | 1 | 1 | Seal in the box lid |

## Wiring

```
ESP32-S3 DevKitC-1      Connection
5V / GND                Regulated 5 V input / common return
3V3                     RTC and SD logic
GPIO8 / GPIO9           SDA / SCL, 4.7 kΩ pull-ups to 3.3 V total
GPIO12 / 11 / 13 / 10   SD SCK / MOSI / MISO / CS
DS3231                  I²C 0x68, VBAT to backup cell
GPIO16 / GPIO17         UART from Pico GP0 (TX) / to Pico GP1 (RX)
GPIO1                   Push button to ground
```

Pico: GP15 → 100 Ω → gate of an AO3400A N-channel MOSFET, with 100 kΩ gate to ground. 5 V → 5.6 Ω (1 W) → LED anode; LED cathode → drain; source → ground. Put 470 µF across the 5 V rail at the LED. Measure the LED current and adjust the resistor to stay within its rating (nominally about 0.35 A). The LED lights a 5 mm spot at 45°; the photodiode looks straight down at the leaf behind the >685 nm filter, with a black baffle between them.

BPW34 anode to ground, cathode to the OPA320 inverting input. Non-inverting input at 0.30 V (100 kΩ from 3.3 V, 10 kΩ to ground, 1 µF bypass). Feedback 100 kΩ in parallel with 22 pF. Output → Pico GP26/ADC0. Change the feedback resistor so the leaf peak lands between 1 and 2.5 V. Common ground; 5 V to Pico VSYS.

Decouple each board with 100 nF and 10 µF. Use sealed cable entries and keep the sensing surfaces clear of coating. Keep the shutter closed over the viewing aperture until the clip is docked on the leaf. Use the unit unplugged from mains.

[OPA320](https://www.ti.com/product/OPA320) · [RP2040 data sheet](https://datasheets.raspberrypi.com/rp2040/rp2040-datasheet.pdf)

## Offline acquisition

Use the Arduino IDE with **esp32 by Espressif Systems 3.x** (board ESP32S3 Dev Module, libraries RTClib and Adafruit BusIO) for `firmware/fluoroleaf/fluoroleaf.ino`, and the Earle Philhower arduino-pico core (board Raspberry Pi Pico) for `firmware/induction/induction.ino`. Format the card FAT32. During the first eight seconds after reset the logger accepts the current UTC Unix time over USB at 115200 baud.

After at least 30 minutes of dark adaptation, press the button or send M. The Pico records 10 ms of dark, switches the LED on for 0.8 s and samples at 100 kS/s. It reports the dark level, Fo (mean at 40–60 µs), the levels near 2 ms and 30 ms, the peak Fm (highest 1 ms mean) and its time, plus log-spaced raw points. Before each session read a non-fluorescent black tile, then run `python analyze.py RUN.csv --blank-row 0` to subtract the optical leak and compute Fv/Fm.

## Bench and field tests

1. Read a non-fluorescent black tile and a stable red fluorescent target. The tile (blank) must be below 5% of a healthy leaf's Fo, and no sample may reach the converter limit.

2. On an oscilloscope check that LED current reaches 90% within 5 µs and stays within 3% over the 0.8 s. Check the amplifier output settles without overshoot.

3. Measure irradiance at the leaf plane with a quantum sensor. On separately dark-adapted areas raise the current by 20% within the LED rating; accept only if Fv/Fm changes by less than 0.02. Check leaf heating stays below 1 °C with a fine thermocouple.

4. Compare matched leaves with a calibrated PAM or continuous-excitation fluorometer on 12 plants spanning irrigated and stress groups, with adjacent spots in random order. Require median absolute Fv/Fm error ≤0.03 and report bias and limits of agreement. Score natural symptoms daily from masked photos. Count 3–5 day leads only against independently dated first yellowing; record false positives and seek independent pathology confirmation.

## Known limitations

Blue leakage, red filter fluorescence, stray sun, an under-powered LED or a slow LED edge can produce plausible but wrong ratios. Continuous excitation can overestimate Fo, which lowers Fv/Fm. The LED is bright enough to harm eyes and must only fire inside the closed clip. A low ratio cannot identify a pathogen or a cause.

## Repository contents

- `BOM.csv`: parts with planning prices in USD
- `hardware/wiring.md`: connections
- `firmware/`: starter sketches, compiled on GitHub at every change; the Pico program also runs on a virtual board; never run on hardware
- `protocol/validation.md`: bench and field tests, with pass criteria
- `sim/`: arithmetic model checks and a firmware type check (`python -m pytest -q sim`)
- `sample_data/schema.csv`: column header only; no observations exist
- `analyze.py`: blank subtraction and Fv/Fm from a logged run

## What the design check found

The first draft measured with a weak LED (about 0.14 mA) and saturated with a 1 W LED (350 mA) on the same spot, reading both through one 12-bit converter. The saturating light was about 2500 times stronger, so keeping it in range would have left the weak measuring signal below one converter step. The draft could not have produced Fv/Fm. It is replaced by continuous excitation: one LED, a fast MOSFET switch and 100 kS/s sampling on a Pico. `sim/model.py` shows the signal budget that ruled out the first draft.

## References

1. Murchie EH, Lawson T (2013). Chlorophyll fluorescence analysis: a guide to good practice and understanding some new applications. *Journal of Experimental Botany*. https://doi.org/10.1093/jxb/ert208
2. Kalaji HM, Schansker G, Ladle RJ, Goltsev V, Bosa K, Allakhverdiev SI, Brestic M, Bussotti F, Calatayud A, Dąbrowski P, Elsheery NI, Ferroni L, Guidi L, Hogewoning SW, Jajoo A, Misra AN, Nebauer SG, Pancaldi S, Penella C, Poli D, Pollastrini M, Romanowska-Duda ZB, Rutkowska B, Serôdio J, Suresh K, Szulc W, Tambussi E, Yanniccari M, Zivcak M (2014). Frequently asked questions about in vivo chlorophyll fluorescence: practical issues. *Photosynthesis Research*. https://doi.org/10.1007/s11120-014-0024-6
3. Maxwell K, Johnson GN (2000). Chlorophyll fluorescence—a practical guide. *Journal of Experimental Botany*. https://doi.org/10.1093/jexbot/51.345.659

## Virtual board

The Pico program also runs, compiled and unchanged, on a [virtual Pico](sim/board) with a modelled leaf under the LED. It returns the leaf's own curve, and it refuses an empty clip and an overloaded amplifier. In the model the light comes on about 8 µs after the previous sample, so each point is about 8 µs later than its label; check this on the bench before reading Fo from a fast leaf.

## Cite
Haddad H. (2026). FluoroLeaf v0.3.0 [Software]. Oasis Agritech. https://doi.org/10.5281/zenodo.25200727

## Use of AI

Much of this repository (code, designs and documentation) was produced with generative AI tools, including Anthropic's Claude, OpenAI Codex and Google Gemini, under the direction of the author. Check anything here before you rely on it. See [AI-USE.md](.github/AI-USE.md) and [how generative AI was used](https://oasisagritech.org/pricing/#ai).

[`okh.toml`](okh.toml) lists where the parts list, build instructions and design files are, in the machine-readable Open Know-How format, so that open hardware search engines and reviewers (for example under DIN SPEC 3105) can find them.

## License

Software: MIT (`LICENSE`). Hardware design: CERN-OHL-P-2.0 (`LICENSE-HARDWARE.txt`). Documentation and data: CC BY 4.0 (`LICENSE-DOCS.txt`).

The [`LICENSES/`](LICENSES/) folder and [`REUSE.toml`](REUSE.toml) record which licence covers each file, in the machine-readable [REUSE](https://reuse.software/) format. Security problems: see [SECURITY.md](.github/SECURITY.md). Contributions: see [CONTRIBUTING.md](.github/CONTRIBUTING.md).

## 3D-printable parts

OpenSCAD source and STL files are in [`hardware/3d/`](hardware/3d/). [Turn them in 3D](https://oasisagritech.org/designs/fluoroleaf/). CAD only: not yet sliced, printed or fit-checked.
