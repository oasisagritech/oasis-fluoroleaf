import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from analyze import ratio
from model import probe_steps


def test_first_draft_probe_signal_was_below_one_adc_step():
    assert probe_steps() < 1


def test_blank_subtraction():
    assert abs(ratio(220, 1020, 20, 20) - 0.8) < 1e-9


def test_unusable_reading_gives_none():
    assert ratio(100, 90) is None and ratio(20, 500, 25, 0) is None
