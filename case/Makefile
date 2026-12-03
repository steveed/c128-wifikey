# Regenerate the case's STLs and preview from the OpenSCAD source, in the repo's openscad
# container.

PARTS    := lid inlay led_plug base
STLS     := $(addprefix stl/,$(addsuffix .stl,$(PARTS)))
OPENSCAD ?= docker compose -f ../docker-compose.yml run --rm -T -w /repo/case openscad openscad

all: $(STLS) preview.png

stl/%.stl: wifikey_case.scad cbm_logo.scad fonts/Michroma-Regular.ttf
	@mkdir -p stl
	$(OPENSCAD) --backend=manifold --export-format=binstl -o $@ -D 'part="$*"' $< </dev/null

preview.png: wifikey_case.scad cbm_logo.scad
	$(OPENSCAD) --render --backend=manifold --projection=p --colorscheme=Tomorrow \
	  --imgsize=1600,1000 --camera=32,22,0,55,0,25,175 -D 'part="assembly"' -o $@ $< </dev/null

# the case against the board's parts: export the models first (see README), then this should
# report an empty object
check:
	$(OPENSCAD) --backend=manifold --export-format=asciistl -o /tmp/check.stl check.scad </dev/null

clean:
	rm -f $(STLS) preview.png

.PHONY: all check clean
