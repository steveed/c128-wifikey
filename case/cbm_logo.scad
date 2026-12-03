// The Commodore C= symbol for the badge, from the C128 LED keyboard's case
// (c128-led-keyboard, case/c128d_case.scad).

// cbm_logo2d: the Commodore C= symbol, d across the C, centered on the C.  Built from the
// logo's construction: a ring (outer radius 1, inner ellipse 0.550 x 0.529 offset 0.021 right)
// cut off by a vertical line at x = 0.305, and two flags, mirror images of each other, each a
// quadrilateral with its outer end slanted about 46 deg, reaching x = 1.058, 0.070 apart.
module cbm_logo2d(d) { cbm_c2d(d); cbm_flag2d(d, 1); cbm_flag2d(d, -1); }
module cbm_c2d(d) {
    scale(d / 2) difference() {
        circle(1, $fn = 96);
        translate([0.021, 0]) scale([0.550, 0.529]) circle(1, $fn = 96);
        translate([0.305, -2]) square([3, 4]);
    }
}
// the upper (s = 1) or lower (s = -1) flag
module cbm_flag2d(d, s) {
    scale(d / 2) scale([1, s]) polygon([[0.314, 0.380], [1.058, 0.380], [0.725, 0.035], [0.314, 0.035]]);
}
