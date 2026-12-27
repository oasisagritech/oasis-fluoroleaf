// FluoroLeaf: logger box, optics head and dark shutter
// CAD drafted and rendered to STL. Not sliced or printed. Licence: CERN-OHL-P-2.0.
// Print the optics head and shutter in matte black ASA. LED at 45 degrees, photodiode straight down behind the 685 nm filter. Check for blue leakage.
// Revision 3 (2026-12-18): optics head slimmed to a tower round the bores on a full-size base; softer box,
// segmented board rails, rounded shutter and leaf plate. Bores, filter slot, shutter slide, posts and fits are unchanged.
include <oasis_lib.scad>
part = "all";  // "all" or one of: box-base, box-lid, optics-head, shutter, leaf-plate
module logger_base() {
  enc_base(118, 76, 32, glands=2);
  translate([18, 8, 2.3]) difference() {                                // ESP32-S3 DevKitC-1
    board_rails(64, 25.8);
    for (x = [12, 40]) translate([x, -3, -1]) cube([12, 33, 8]);        // two gaps in each rail: same grip, less plastic
  }
  translate([22, 44, 2.3]) board_posts([[0,0],[34,0],[0,18],[34,18]]);  // microSD breakout
  translate([70, 46, 2.3]) board_posts([[0,0],[32,0],[0,17],[32,17]]);  // DS3231 module
}
module logger_lid() { enc_lid(118, 76); }

module optics_head() {
  difference() {
    union() {
      rbox_soft(52, 36, 6.6, 4, top=0.8);                                          // base: full footprint over the shutter slide
      // tower round the bores: 18 mm wide (walls 2.4 mm or more round the filter slot), 45-degree fillet into the base
      hull() {
        translate([11, 9, 0]) rbox(41, 18, 6.6, 3);
        translate([8.6, 6.6, 6.6]) rbox(43.4, 22.8, 0.01, 3);
        translate([11, 9, 9]) rbox_soft(41, 18, 21, 3, top=1.2);
      }
    }
    translate([20, 18, -1]) cylinder(d=5.5, h=8);                                  // 5 mm leaf spot
    translate([20, 18, 2]) cylinder(d=9, h=40);                                    // photodiode bore
    translate([20, 18, 14]) cube([13, 13, 1.6], center=true);                      // filter slot
    translate([13.5, 11.5, 13.2]) cube([45, 13, 1.6]);
    translate([20, 18, 1]) rotate([0, 45, 0]) cylinder(d=10, h=45);                // LED bore at 45 deg
    translate([-1, 2, 2.2]) cube([54, 32, 1.8]);                                   // shutter slide
  }
}
module shutter() {
  difference() {
    union() {
      linear_extrude(1.4) rr2(0, 0, 62, 31.4, 2);
      translate([60, 0, 0]) hull() {                                               // pull tab, rounded
        translate([0, 0, 0]) cube([3, 31.4, 1.4]);
        translate([1.5, 1.5, 0]) cylinder(d=3, h=6); translate([1.5, 29.9, 0]) cylinder(d=3, h=6);
        translate([0, 1.5, 0]) cube([3, 28.4, 6]);
      }
    }
    translate([47, 15.7, -1]) cylinder(d=6.5, h=5);
  }
}
module rr2(x0, y0, x1, y1, r) { hull() for (x = [x0 + r, x1 - r], y = [y0 + r, y1 - r]) translate([x, y]) circle(r = r); }
module leaf_plate() { difference() { rbox_soft(52, 36, 4, 4, top=0.8); translate([20, 18, 2.8]) cylinder(d=16, h=3); } }

mat_scale() if (part == "box-base") logger_base();
mat_scale() if (part == "box-lid") logger_lid();
mat_scale() if (part == "optics-head") optics_head();
mat_scale() if (part == "shutter") shutter();
mat_scale() if (part == "leaf-plate") leaf_plate();
mat_scale() if (part == "all") {
  translate([0, 0, 0]) logger_base();
  translate([0, 95, 0]) logger_lid();
  translate([140, 0, 0]) optics_head();
  translate([140, 45, 0]) shutter();
  translate([140, 85, 0]) leaf_plate();
}
