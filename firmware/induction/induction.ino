// FluoroLeaf sampler (Raspberry Pi Pico). Continuous-excitation chlorophyll fluorescence induction:
// 10 ms dark, then the blue LED on for 0.8 s while the photodiode amplifier is sampled at 100 kS/s.
// On request 'F' replies: "status,dark,fo,fj,fi,fm,tfm_us" and one line of log-spaced raw points.
#include <Arduino.h>
#include "hardware/adc.h"
#include "hardware/regs/adc.h"
#include "hardware/structs/adc.h"
#include "hardware/clocks.h"

const int LED_PIN = 15;                 // gate of the logic-level MOSFET
const uint32_t RATE = 100000;           // samples per second (10 us each)
const int PRE = 1000;                   // 10 ms dark
const int TOTAL = PRE + 80000;          // + 0.8 s of light
static uint16_t trace[TOTAL];

static float mean(int from, int count) {
  uint32_t sum = 0;
  for (int i = from; i < from + count; ++i) sum += trace[i];
  return (float)sum / count;
}

void setup() {
  pinMode(LED_PIN, OUTPUT); digitalWrite(LED_PIN, LOW);
  Serial1.setTX(0); Serial1.setRX(1); Serial1.begin(115200);
  adc_init(); adc_gpio_init(26); adc_select_input(0);
  adc_set_clkdiv(clock_get_hz(clk_adc) / (float)RATE - 1.0f);
  adc_fifo_setup(true, false, 1, false, false);
}

void loop() {
  if (!Serial1.available() || Serial1.read() != 'F') return;
  adc_run(false); adc_fifo_drain();
  adc_hw->fcs |= ADC_FCS_OVER_BITS;
  noInterrupts();
  adc_run(true);
  for (int i = 0; i < TOTAL; ++i) {
    if (i == PRE) digitalWrite(LED_PIN, HIGH);
    trace[i] = adc_fifo_get_blocking();
  }
  digitalWrite(LED_PIN, LOW);
  adc_run(false);
  interrupts();
  bool lost = adc_hw->fcs & ADC_FCS_OVER_BITS;

  float dark = mean(0, PRE);
  float fo = mean(PRE + 4, 3) - dark;       // 40-60 us after switch-on
  float fj = mean(PRE + 195, 11) - dark;    // about 2 ms
  float fi = mean(PRE + 2950, 101) - dark;  // about 30 ms
  float fm = -1e6f; int at = 0; bool rails = false;
  for (int i = PRE; i < TOTAL; ++i) if (trace[i] >= 4090) rails = true;
  for (int i = PRE + 100; i + 100 <= TOTAL; i += 100) {  // 1 ms blocks
    float level = mean(i, 100) - dark;
    if (level > fm) { fm = level; at = i - PRE + 50; }
  }
  const char *status = lost ? "capture_lost" : rails ? "rail" : (fo <= 0 || fm <= fo) ? "signal_invalid" : "ok";
  Serial1.printf("%s,%.2f,%.2f,%.2f,%.2f,%.2f,%ld\n", status, dark, fo, fj, fi, fm, (long)at * 10);
  float next = 1;                                        // log-spaced raw points, "us:code"
  for (int k = 1; k < TOTAL - PRE; ++k) if (k >= next) {
    Serial1.printf("%ld:%u;", (long)k * 10, trace[PRE + k]);
    next = k * 1.15f + 1;
  }
  Serial1.printf("\n");
}
