# The WiFiKey's firmware.  Builds run in the ESP-IDF container (see ../docker-compose.yml);
# flashing and the monitor need the USB port and run a small host-side esptool.
#
#   make build        compile into build/ (first run pulls the ~2 GB image, a few minutes)
#   BOARD=wifikey     with any target: the WiFiKey board's build, in build-wifikey/ (main/pins.h)
#   make test         host tests: the typist, protocol, USB key map and MCP, with the container's gcc
#   make menuconfig   ESP-IDF configuration UI
#   make flash        write bootloader + partitions + blank otadata + app over USB
#   make ota          build and send it over Wi-Fi: TOKEN=<key> (or C128_TOKEN in the environment),
#                     WIFIKEY=<address> (default c128-wifikey.local); docs/ota.md
#   make monitor      serial console at 115200 (quit: ctrl-a then k)
#   make c128 ARGS=   drive the line protocol over USB, e.g. ARGS='file game.bas' (tools/c128.py)
#   make clean

COMPOSE := docker compose -f ../docker-compose.yml
BOARD   ?=
ifeq ($(BOARD),)
BUILD   ?= build
APP     := c128-wifikey
IDF     := idf.py
else ifeq ($(BOARD),wifikey)
BUILD   ?= build-wifikey
APP     := c128-wifikey-board
IDF     := idf.py -B $(BUILD) -DBOARD=$(BOARD)
else
$(error BOARD is empty (the devkit) or wifikey)
endif
# the devkit's USB port, else its UART port (the console in USB host mode)
PORT    ?= $(firstword $(wildcard /dev/cu.usbmodem*) $(wildcard /dev/cu.usbserial* /dev/cu.wchusbserial*))
VENV    := .venv
WIFIKEY ?= c128-wifikey.local
TOKEN   ?= $(C128_TOKEN)
ESPTOOL := $(VENV)/bin/esptool

build:
	$(COMPOSE) run --rm idf $(IDF) build

TYPIST_CC := gcc -std=c11 -O1 -Wall -Wextra -Werror -Imain -o /tmp/typist_test test/test_typist.c main/typist.c
CJSON := /opt/esp/idf/components/json/cJSON
MCP_CC := gcc -std=c11 -D_DEFAULT_SOURCE -O1 -Wall -Wextra -Werror -Imain -I$(CJSON) -o /tmp/mcp_test test/test_mcp.c main/mcp.c $(CJSON)/cJSON.c -lm
HIDMAP_CC := gcc -std=c11 -D_DEFAULT_SOURCE -O1 -Wall -Wextra -Werror -Imain -o /tmp/hidmap_test test/test_hidmap.c main/hidmap.c main/proto.c main/typist.c
PROTO_CC := gcc -std=c11 -D_DEFAULT_SOURCE -O1 -Wall -Wextra -Werror -Imain -o /tmp/proto_test test/test_proto.c main/proto.c main/typist.c
test:
	$(COMPOSE) run --rm --entrypoint sh idf -c '\
		$(TYPIST_CC) && /tmp/typist_test && \
		$(PROTO_CC) && /tmp/proto_test && \
		$(HIDMAP_CC) && /tmp/hidmap_test && \
		$(MCP_CC) && /tmp/mcp_test'

menuconfig:
	$(COMPOSE) run --rm idf $(IDF) menuconfig

clean:
	$(COMPOSE) run --rm idf $(IDF) fullclean

$(ESPTOOL):
	python3 -m venv $(VENV)
	$(VENV)/bin/pip install --quiet esptool

# The build's own list: bootloader, partition table, a blank otadata (so it boots the app just
# written and not an older one in the other slot) and the app.
flash: $(ESPTOOL)
	@test -n "$(PORT)" || (echo "no /dev/cu.usbmodem* or usbserial* found; plug the devkit in, or pass PORT=" && exit 1)
	@test -f $(BUILD)/flash_args || (echo "no $(BUILD)/flash_args: build first" && exit 1)
	cd $(BUILD) && $(abspath $(ESPTOOL)) --chip esp32s3 --port $(PORT) --baud 921600 write-flash @flash_args

ota: build
	@test -n "$(TOKEN)" || (echo "no key: TOKEN=<key> or C128_TOKEN (the web page's Access panel, or ctrl-] d on the console)" && exit 1)
	@curl -sS --fail-with-body --max-time 180 -H "Authorization: Bearer $(TOKEN)" \
	    -H "Content-Type: application/octet-stream" --data-binary @$(BUILD)/$(APP).bin \
	    http://$(WIFIKEY)/api/ota

monitor:
	@test -n "$(PORT)" || (echo "no /dev/cu.usbmodem* or usbserial* found" && exit 1)
	screen $(PORT) 115200

# the line protocol from the Mac (tools/c128.py; pyserial comes with esptool)
c128: $(ESPTOOL)
	@test -n "$(PORT)" || (echo "no /dev/cu.usbmodem* or usbserial* found" && exit 1)
	$(VENV)/bin/python tools/c128.py --port $(PORT) $(ARGS)

.PHONY: test build menuconfig clean flash ota monitor c128
