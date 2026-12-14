// FluoroLeaf: logger box, optics head and dark shutter
// CAD drafted and rendered to STL. Not sliced or printed. Licence: CERN-OHL-P-2.0.
// Print the optics head and shutter in matte black ASA. LED at 45 degrees, photodiode straight down behind the 685 nm filter. Check for blue leakage.
include <oasis_lib.scad>
part = "all";  // "all" or one of: box-base, box-lid, optics-head, shutter, leaf-plate
module logger_base() {
  enc_base(118, 76, 32, glands=2);
  translate([18, 8, 2.3]) board_rails(64, 25.8);                       // ESP32-S3 DevKitC-1
  translate([22, 44, 2.3]) board_posts([[0,0],[34,0],[0,18],[34,18]]);  // microSD breakout
  translate([70, 46, 2.3]) board_posts([[0,0],[32,0],[0,17],[32,17]]);  // DS3231 module
}
module logger_lid() { enc_lid(118, 76); }

module optics_head() {
  difference() {
    rbox(52, 36, 30, 4);
    translate([20, 18, -1]) cylinder(d=5.5, h=8);                                  // 5 mm leaf spot
    translate([20, 18, 2]) cylinder(d=9, h=40);                                    // photodiode bore
    translate([20, 18, 14]) cube([13, 13, 1.6], center=true);                      // filter slot
    translate([13.5, 11.5, 13.2]) cube([45, 13, 1.6]);
    translate([20, 18, 1]) rotate([0, 45, 0]) cylinder(d=10, h=45);                // LED bore at 45 deg
    translate([-1, 2, 2.2]) cube([54, 32, 1.8]);                                   // shutter slide
  }
}
module shutter() { difference() { union() { cube([62, 31.4, 1.4]); translate([60, 0, 0]) cube([3, 31.4, 6]); } translate([47, 15.7, -1]) cylinder(d=6.5, h=5); } }
module leaf_plate() { difference() { rbox(52, 36, 4, 4); translate([20, 18, 2.8]) cylinder(d=16, h=3); } }

if (part == "box-base") logger_base();
if (part == "box-lid") logger_lid();
if (part == "optics-head") optics_head();
if (part == "shutter") shutter();
if (part == "leaf-plate") leaf_plate();
if (part == "all") {
  translate([0, 0, 0]) logger_base();
  translate([0, 95, 0]) logger_lid();
  translate([140, 0, 0]) optics_head();
  translate([140, 45, 0]) shutter();
  translate([140, 85, 0]) leaf_plate();
}
