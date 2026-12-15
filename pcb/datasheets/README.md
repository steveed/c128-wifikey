# Datasheets

The manufacturers' datasheets the board's footprints, pinouts and placement rotations were
checked against.  They are not kept in the repository (they are the makers' documents to
publish); download each one here under the file name shown, which is the name the code comments
and `pcb/README.md` refer to.  `*.pdf` in this folder is ignored by git.

| File | Part | Used for | Datasheet |
|---|---|---|---|
| `C2913206.pdf` | Espressif ESP32-S3-MINI-1-N8 (U1) | pin layout, placement rotation | [Espressif](https://www.espressif.com/sites/default/files/documentation/esp32-s3-mini-1_mini-1u_datasheet_en.pdf), [LCSC C2913206](https://www.lcsc.com/product-detail/C2913206.html) |
| `C109471.pdf` | WCH CH446Q, crosspoint (U3) | the CH446Q symbol, placement rotation | [WCH CH446DS1](https://www.wch-ic.com/downloads/CH446DS1_PDF.html), [LCSC C109471](https://www.lcsc.com/product-detail/C109471.html) |
| `C150097.pdf` | WCH CH442E, USB 2.0 2:1 switch (U5) | pins, select polarity, 3.3 V | [LCSC C150097](https://www.lcsc.com/product-detail/C150097.html) |
| `C55136.pdf` | Silergy SY6280AAC, USB-A power switch (U6) | pins, Ilim = 6800 / Rset, EN active high | [LCSC C55136](https://www.lcsc.com/product-detail/C55136.html) |
| `C8328.pdf` | Jing Extension 904-131A2032S10100, USB-A receptacle (J4) | pins, outline, PCB layout | [LCSC C8328](https://www.lcsc.com/product-detail/C8328.html) |
| `C41417453.pdf` | SHOU HAN TYPE-C 16P 3MD 040, USB-C receptacle (J1) | the J1 footprint, its placement rotation | [LCSC C41417453](https://www.lcsc.com/product-detail/C41417453.html) |
| `C7519.pdf` | ST USBLC6-2SC6, USB ESD protection (U7, U8) | package and marking drawings, placement rotation | [LCSC C7519](https://www.lcsc.com/product-detail/C7519.html) |
| `C22790.pdf` | UNI-ROYAL 0603 resistors, 12 k (the SY6280's Rset) | series sheet | [LCSC C22790](https://www.lcsc.com/product-detail/C22790.html) |
| `FCI-C-DSUB-0064.pdf` | FCI D-sub, solder cup, size 25 (revision 1's J2, J3) | revision 1's edge-straddle DB25 footprints (`tools/gen_fp.py`, removed in revision 2) | FCI / Amphenol drawing C-DSUB-0064 |

Each LCSC page links the datasheet it stocks the part against.
