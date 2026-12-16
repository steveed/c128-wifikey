#!/usr/bin/env python3
"""Generate the keyboard splitter (pcb/splitter/): schematic, project and a placed 2-layer board.

    docker compose run --rm -e KICAD_SYMBOLS=/usr/share/kicad/symbols kicad \\
        python3 pcb/tools/gen_splitter.py [--force]

The splitter plugs into the 128D's keyboard socket and passes the keyboard through, with a
2x13 header for the WiFiKey's ribbon on the way:

- J1, a right-angle male DB25 on the north edge, into the 128D's socket;
- J2, a right-angle female DB25 on the south edge, for the keyboard's plug;
- J3, an upright 2x13 box header between them, an IDC-26 ribbon to the WiFiKey's J2.

Every D-sub pin runs J1 to J2 straight through, and J3 taps each in the LED keyboard's order
(rev3_sch.HOST_PINS, the same table as the WiFiKey's header): header pin n is ribbon conductor
n, odd pins to D-sub 1..13, even pins to D-sub 14..25, pin 26 open.  D-sub 2 has no line on the
128D's keyboard; it is passed through anyway.  The two D shells are tied to each other (SHIELD)
and to nothing else.

The schematic is rewritten each run.  The board is written placed and routed (route(): 25
lines, no vias), and is not overwritten without --force once it exists.  Nothing on it is
assembled by the fab: the three connectors are through-hole and soldered by the builder.
"""
import json
import os
import sys
import uuid

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import rev3_sch as G  # noqa: E402  the LED keyboard's generator: the sheet builder and HOST_PINS

PCB = os.path.normpath(os.path.join(HERE, ".."))
OUT = os.path.join(PCB, "splitter")
NAME = "c128-splitter"
G.PROJECT = NAME
G.OUT_DIR = OUT
G.UUID_NS = uuid.uuid5(uuid.NAMESPACE_DNS, "splitter.c128-wifikey")

DB_MALE_FP = "Connector_Dsub:DSUB-25_Pins_Horizontal_P2.77x2.84mm_EdgePinOffset9.90mm_Housed_MountingHolesOffset11.32mm"
DB_FEMALE_FP = "Connector_Dsub:DSUB-25_Socket_Horizontal_P2.77x2.84mm_EdgePinOffset9.90mm_Housed_MountingHolesOffset11.32mm"
HDR_FP = "Connector_IDC:IDC-Header_2x13_P2.54mm_Vertical"
SYMBOL = {"J1": "Connector:DB25_Pins_MountingHoles", "J2": "Connector:DB25_Socket_MountingHoles",
          "J3": "Connector_Generic:Conn_02x13_Odd_Even"}

W, H, R = 56.0, 44.0, 1.0           # outline, mm
X0, Y0 = 100.0, 80.0
EDGE = 12.74                         # the DB25 footprints' board edge, from pin 1's row (fab layer)
TRACK = 0.3                          # every line, the power ones too: a keyboard draws little
HDR_ROW = 2.54                       # J3's row spacing
GAP = 1.9                            # courtyard to courtyard at least, for the routing between rows


def dsub_of(pin):
    """D-sub pin for header pin `pin` (None for 26)."""
    if pin == 26:
        return None
    return (pin + 1) // 2 if pin % 2 else 13 + pin // 2


NET = {}                             # D-sub pin -> net
for hp, net in G.HOST_PINS.items():
    d = dsub_of(hp)
    if d:
        NET[d] = net or f"DSUB{d}"
assert sorted(NET) == list(range(1, 26))


# --- schematic ----------------------------------------------------------------------------

def build(sh):
    sh.text("C128 keyboard splitter.  J1 plugs into the 128D's keyboard socket, the keyboard plugs into J2, and every\n"
            "D-sub line runs straight through.  J3 takes an IDC-26 ribbon to the WiFiKey's host header: pin n is\n"
            "ribbon conductor n, odd pins to D-sub 1..13, even pins to 14..25, pin 26 open (the LED keyboard's order).\n"
            "D-sub 2 has no line on the 128D's keyboard and passes through unused.  The two shells are tied together only.",
            (40, 30), 1.27)
    j1 = sh.symbol(SYMBOL["J1"], "J1", "to the 128D (DB25 male, right angle)", (80, 110),
                   footprint=DB_MALE_FP)
    j2 = sh.symbol(SYMBOL["J2"], "J2", "keyboard (DB25 female, right angle)", (250, 110),
                   footprint=DB_FEMALE_FP)
    j3 = sh.symbol(SYMBOL["J3"], "J3", "to the WiFiKey (IDC-26)", (165, 110),
                   footprint=HDR_FP)
    for j in (j1, j2):
        for d, net in NET.items():
            sh.connect(j, d, net, stub=7.62, kind="label")
        sh.connect(j, "SH", "SHIELD", stub=7.62, kind="label")
    for hp in range(1, 27):
        d = dsub_of(hp)
        sh.connect(j3, hp, NET[d] if d else None, stub=7.62, kind="label")


def write_schematic():
    root = G.Sheet(f"{NAME}.kicad_sch", "C128 keyboard splitter", page=1)
    build(root)
    root.emit(is_root=True)
    return root


def write_project(root_uuid):
    pro = json.load(open(os.path.join(PCB, "c128-wifikey.kicad_pro"), encoding="utf-8"))
    pro["meta"]["filename"] = f"{NAME}.kicad_pro"
    pro["sheets"] = [[root_uuid, NAME]]
    pro["boards"] = []
    pro["net_settings"]["netclass_patterns"] = [{"netclass": "Power", "pattern": n} for n in ("GND", "+5V_KB")]
    pro["board"]["design_settings"]["drc_exclusions"] = []
    pro.pop("kicad_routing_tools", None)
    with open(os.path.join(OUT, f"{NAME}.kicad_pro"), "w", encoding="utf-8") as f:
        json.dump(pro, f, indent=2)
        f.write("\n")


# --- board --------------------------------------------------------------------------------

def write_board(root):
    import pcbnew
    import gen_board as B

    path = os.path.join(OUT, f"{NAME}.kicad_pcb")
    if os.path.exists(path) and "--force" not in sys.argv:
        print("gen_splitter: board exists, not touched (--force to start over)")
        return
    mm = pcbnew.FromMM
    board = pcbnew.NewBoard(path)
    board.SetCopperLayerCount(2)
    B.X0, B.Y0, B.W, B.H, B.R = X0, Y0, W, H, R
    B.outline(board)
    nets = {}

    def net(name):
        if name not in nets:
            n = pcbnew.NETINFO_ITEM(board, name)
            board.Add(n)
            nets[name] = n
        return nets[name]

    def place(lib_name, ref, value, x, y, deg, pin_net):
        lib, name = lib_name.split(":")
        fp = pcbnew.FootprintLoad(f"/usr/share/kicad/footprints/{lib}.pretty", name)
        fp.SetFPID(pcbnew.LIB_ID(lib, name))              # as F8 would link it, library and all
        fp.SetField("LCSC", "")                           # the symbols' field: hand-soldered, no number
        fp.GetField("LCSC").SetVisible(False)
        fp.SetField("Description", root.default_prop(SYMBOL[ref], "Description"))
        fp.GetField("Description").SetVisible(False)
        fp.SetReference(ref)
        fp.SetValue(value)
        fp.SetPosition(pcbnew.VECTOR2I(mm(x), mm(y)))
        fp.SetOrientationDegrees(deg)
        board.Add(fp)
        for p in fp.Pads():
            n = pin_net(p.GetNumber())
            if n:
                p.SetNet(net(n))
        fp.SetLocked(True)
        return fp

    def dsub_net(num):
        return "SHIELD" if num == "SH" else NET[int(num)]

    def hdr_net(num):
        d = dsub_of(int(num))
        return NET[d] if d else f"unconnected-(J3-Pin_{num}-Pad{num})"

    # pin 1 of all three toward the east: J1 turned 180 (facing north), J2 as drawn (facing
    # south), J3 turned 270, so the rows run in the same order and the lines need no crossings
    px = X0 + W / 2 + 33.24 / 2
    y1 = Y0 + EDGE                                   # J1's pins 1-13, its 14-25 2.84 north
    y2 = Y0 + H - EDGE                               # J2's pins 1-13, its 14-25 2.84 south
    hy = (y1 + 2.31 + y2 - 2.31) / 2 - (6.265 - 3.725) / 2   # J3 centred between the bodies
    place(DB_MALE_FP, "J1", "to the 128D (DB25 male, right angle)", px, y1, 180, dsub_net)
    place(DB_FEMALE_FP, "J2", "keyboard (DB25 female, right angle)", px, y2, 0, dsub_net)
    place(HDR_FP, "J3", "to the WiFiKey (IDC-26)", px - (33.24 - 30.48) / 2, hy, 270, hdr_net)
    gap1 = (hy - 3.725) - (y1 + 2.31)
    gap2 = (y2 - 2.31) - (hy + 6.265)
    assert min(gap1, gap2) >= GAP - 0.01, (gap1, gap2)
    route(board, nets)
    B.note(board, "north: J1 DB25 male, into the 128D", (X0 + W / 2, Y0 - 3))
    B.note(board, "south: J2 DB25 female, the keyboard", (X0 + W / 2, Y0 + H + 3))
    board.Save(path)
    print(f"gen_splitter: wrote a {W:g} x {H:g} mm 2-layer board, placed and routed, J3 {gap1:.2f} / {gap2:.2f} mm from the DB25s")


def route(board, nets):
    """Draw every line: no vias, no crossings.

    With pin 1 of all three connectors to the east, each row keeps its order from J1 through
    J3 to J2; only the pitches differ (2.77 mm on the D-subs, 2.54 on the header), so each line
    jogs a little.  D-sub 1-13 run on F.Cu, from J1's south row to J3's north (odd) row to J2's
    north row.  D-sub 14-25 run on B.Cu, from J1's north row to J3's south (even) row to J2's
    south row.  Where a line has to pass the other row of a connector it goes through the gap
    between two pads: midway on the D-subs (1.17 mm between pads), and on the header 1.27 mm
    east of the pad it is heading for, turning onto it between the header's two rows.
    """
    import pcbnew
    mm = pcbnew.FromMM
    fps = {f.GetReference(): f for f in board.GetFootprints()}

    def pad(ref, num):
        p = next(p for p in fps[ref].Pads() if p.GetNumber() == str(num))
        v = p.GetPosition()
        return pcbnew.ToMM(v.x), pcbnew.ToMM(v.y)

    def line(name, layer, pts):
        for a, b in zip(pts, pts[1:]):
            if a == b:
                continue
            s = pcbnew.PCB_TRACK(board)
            s.SetStart(pcbnew.VECTOR2I(mm(a[0]), mm(a[1])))
            s.SetEnd(pcbnew.VECTOR2I(mm(b[0]), mm(b[1])))
            s.SetWidth(mm(TRACK))
            s.SetLayer(layer)
            s.SetNet(nets[name])
            board.Add(s)

    def jog(x0, y0, x1, y1):
        """From (x0, y0) straight down, 45 degrees across to x1, arriving at (x1, y1)."""
        return [(x0, y0), (x0, y1 - abs(x1 - x0)), (x1, y1)]

    s = HDR_ROW / 2                                  # J3's gaps sit this far east of its pins
    y2 = pad("J2", 1)[1]                             # J2's north row
    for d in range(1, 26):
        hp = 2 * d - 1 if d <= 13 else 2 * (d - 13)
        a, h, b = pad("J1", d), pad("J3", hp), pad("J2", d)
        gx = h[0] + s
        if d <= 13:                                  # F.Cu: J3's north (odd) row, then on through its south row
            pts = jog(*a, h[0], h[1] - 1.5) + [h, (h[0], h[1] + s), (gx, h[1] + s)]
            pts += jog(gx, h[1] + HDR_ROW + 1.5, b[0], b[1] - 1.5) + [b]
            layer = pcbnew.F_Cu
        else:                                        # B.Cu: through J3's north row to its south (even) row
            pts = jog(*a, gx, h[1] - HDR_ROW - 1.5) + [(gx, h[1] - s), h]
            pts += jog(*h, b[0], y2 - 1.5) + [b]     # then through J2's north row to its south row
            layer = pcbnew.B_Cu
        line(NET[d], layer, pts)
    sh1 = sorted(pcbnew.ToMM(p.GetPosition()) for p in fps["J1"].Pads() if p.GetNumber() == "SH")
    sh2 = sorted(pcbnew.ToMM(p.GetPosition()) for p in fps["J2"].Pads() if p.GetNumber() == "SH")
    for a, b in zip(sh1, sh2):                       # the shells, down each side
        line("SHIELD", pcbnew.F_Cu, [tuple(a), tuple(b)])
    # and across the north edge on B.Cu, north of every line (KiCad doesn't count the shell
    # between a connector's two mounting holes as a connection)
    (wx, wy), (ex, ey) = sh1
    top = Y0 + 2.0
    line("SHIELD", pcbnew.B_Cu, [(wx, wy), (wx, top), (ex, top), (ex, ey)])


def main():
    os.makedirs(OUT, exist_ok=True)
    root = write_schematic()
    write_project(root.uuid)
    print(f"gen_splitter: wrote {NAME}.kicad_sch and .kicad_pro in {os.path.relpath(OUT)}")
    write_board(root)


if __name__ == "__main__":
    main()
