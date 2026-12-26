import test from "node:test"; import assert from "node:assert/strict"; import { fileURLToPath } from "node:url"; import { pico } from "./pico.mjs";
const UF2 = process.env.PROGRAM || fileURLToPath(new URL("./build/induction.ino.uf2", import.meta.url));
// A leaf under the blue LED: fluorescence rises from Fo through J and I to Fm.
const p = pico(UF2), { mcu } = p; let out = "", leaf = null, on = null, dark = 120, offAt = null;
mcu.uart[0].onByte = (b) => (out += String.fromCharCode(b));
mcu.gpio[15].addListener((s) => { if (s === 1) on = p.now(); else if (on !== null) { offAt = p.now(); } });
const curve = (us) => { const { fo, fj, fi, fm } = leaf, e = (tau) => 1 - Math.exp(-us / tau); return fo + (fj - fo) * e(300) + (fi - fj) * e(8000) + (fm - fi) * e(70000); };
const done = mcu.adc.completeADCRead.bind(mcu.adc);
mcu.adc.completeADCRead = (v, e) => { const us = on !== null && offAt === null ? (p.now() - on) / 1000 : -1; done(Math.max(0, Math.min(4095, Math.round(dark + (us >= 0 && leaf ? curve(us) : 0)))), e); };
p.run(100);
const ask = (l) => { leaf = l; on = offAt = null; out = ""; mcu.uart[0].feedByte(70); p.run(2500, () => out.split("\n").length > 2); return out.split("\n"); };
const near = (got, want, share) => assert.ok(Math.abs(got - want) <= share * want, `${got} is not near ${want}`);
test("a healthy leaf gives back its own curve", () => {
  const [line, trace] = ask({ fo: 500, fj: 1100, fi: 1700, fm: 2500 }), [status, ...v] = line.trim().split(","), [d, fo, fj, fi, fm] = v.map(Number);
  assert.equal(status, "ok"); near(d, 120, 0.01); near(fo, curve(50), 0.04); near(fj, curve(2000), 0.01); near(fi, curve(30000), 0.01); near(fm, 2500, 0.01);
  near((offAt - on) / 1e6, 800, 0.001);  // the light is on for 0.8 s and then off
  for (const [us, code] of trace.split(";").filter(Boolean).map((s) => s.split(":").map(Number))) assert.ok(Math.abs(code - 120 - curve(us + 8)) < 3, `${us} us: ${code}`);
});
test("no leaf and too much light are refused", () => { assert.ok(ask({ fo: 0, fj: 0, fi: 0, fm: 0 })[0].startsWith("signal_invalid")); assert.ok(ask({ fo: 1500, fj: 3000, fi: 4000, fm: 4500 })[0].startsWith("rail")); });
