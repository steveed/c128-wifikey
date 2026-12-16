# The board's renders and models, and the case.  The firmware has its own Makefile
# (firmware/), and so does the case (case/).
BOARD := pcb/c128-wifikey.kicad_pcb
BUILD := build
KICAD := docker compose run --rm kicad kicad-cli

.PHONY: models render case

# The ESP32-S3-MINI-1's 3D model, which the KiCad library lacks: Espressif's
# (github.com/espressif/kicad-libraries, CC-BY-SA 4.0 with KiCad's library exception), pinned to
# a commit.  The board's U1 points at build/3dmodels, so pcbnew's 3D viewer shows it too.
ESPRESSIF_LIB := https://raw.githubusercontent.com/espressif/kicad-libraries/d5b68fd9269c639b3a60681e00b91df33b4db4a3
models: $(BUILD)/3dmodels/ESP32-S3-MINI-1.STEP
$(BUILD)/3dmodels/%.STEP:
	mkdir -p $(dir $@)
	curl -fsSL -o $@ $(ESPRESSIF_LIB)/3dmodels/espressif.3dshapes/$*.STEP

# the board at an angle, into build/render/ and pcb/wifikey.png (committed, shown in the READMEs)
render: models
	mkdir -p $(BUILD)/render
	$(KICAD) pcb render --quality high --background transparent --width 1600 --height 1100 --perspective \
		--rotate "-45,0,-20" --zoom 0.9 -o $(BUILD)/render/wifikey-iso.png $(BOARD)
	cp $(BUILD)/render/wifikey-iso.png pcb/wifikey.png

case:
	$(MAKE) -C case
