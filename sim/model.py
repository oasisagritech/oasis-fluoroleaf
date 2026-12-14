"""Signal budget that rules out the first draft (weak probe + saturating LED on one 12-bit ADC)."""
ADC_STEPS = 4096
SPAN_V = 3.0  # usable amplifier swing above its 0.30 V offset


def probe_steps(probe_ma=0.14, saturating_ma=350.0, fm_over_fo=5.0):
    """ADC steps left for the probe-induced Fo signal when the saturating-light peak just fits."""
    peak_over_probe = saturating_ma / probe_ma * fm_over_fo
    return SPAN_V / peak_over_probe / 3.3 * ADC_STEPS
