# WiFiKey firmware updates over Wi-Fi

The WiFiKey sits in its case on the 128D, on Wi-Fi with a web server and a sign-in, so new
firmware arrives the same way, with no cable to the Mac.  `firmware/main/ota.c` does it.

## Once, over USB

A new WiFiKey needs one USB flash: the partition table with two app slots
(`firmware/partitions.csv`), a bootloader that can roll back, and the app.  From `firmware/`:

```
make build
make flash
```

`make flash` writes the build's own list (`build/flash_args`): bootloader, partition table, a
blank `otadata` and the app in `ota_0`.  `nvs` is left alone, so the Wi-Fi network, the key and
password, the locks, the USB mode and the key maps all survive a reflash.  Or flash a release's
`c128-wifikey-full.bin` at 0x0: `esptool --chip esp32s3 write-flash 0x0 c128-wifikey-full.bin`.

## Updating

Three ways, all behind the sign-in (the password on the page, or the key):

- **The latest release.** The web page's *Firmware* panel: *Check for update*, then *Install*.
  Or the protocol, from the console, `make c128` or the page's command box: `update check`
  answers `ok running=<version> latest=<version>`, `update` installs the latest if it differs,
  `update force` installs it anyway.  The WiFiKey fetches
  `https://github.com/steveed/c128-wifikey/releases/latest/download/c128-wifikey.bin`
  itself over HTTPS (ESP-IDF's certificate bundle), so it needs the internet, not the Mac.
- **A build from the Mac.** `make ota TOKEN=<key>` builds the WiFiKey and posts
  `build/c128-wifikey.bin` to `http://c128-wifikey.local/api/ota` (`WIFIKEY=10.0.0.128`
  if mDNS doesn't answer; `C128_TOKEN` in the environment does instead of `TOKEN=`).
- **A file.** The *Firmware* panel's upload takes a `c128-wifikey.bin`.

`status` (and the page) shows `version=`: `git describe` of what it was built from, so a release
reports its tag (`v0.2.0`) and a local build something like `v0.2.0-3-gabc1234-dirty`.

### What happens

1. The image is written into the app slot that isn't running, as it arrives.  Before anything is
   erased, the start is checked: an app image (not a full flash image), for the ESP32-S3, and
   the project `c128-wifikey` (so a keyboard build is refused).
2. At the end ESP-IDF checks the whole image and its SHA-256, and marks that slot to boot.  A
   truncated or damaged image is refused and the running app carries on.
3. The WiFiKey answers `ok installed <version>, restarting`, lets go of every key on the 128D, and
   restarts a second later.
4. The new app boots "pending".  Once it is back on Wi-Fi it is kept.  If it crashes first, the
   bootloader goes back to the previous app at the next boot; if it runs but isn't on the
   network within two minutes, it goes back itself.  So a bad build never leaves a WiFiKey only a
   USB cable can fix.

Rollback means a new version that can't join the network is refused even if the network was the
problem (the router down at the time): the WiFiKey stays on the version it had, and the update
can be tried again.

## Releases

Pushing a tag `v*` runs `.github/workflows/firmware-release.yml`.  It builds in
`espressif/idf:release-v5.4`, checks the build reports the tag as its version, and publishes a
release with:

- `c128-wifikey.bin`: the app, which `update` fetches (the name must stay)
- `c128-wifikey-full.bin`: the whole flash, for USB at 0x0

```
git tag v0.3.0 && git push origin v0.3.0
```

## Tested on the bench WiFiKey

- the first USB flash onto the new table kept the token, Wi-Fi and key maps
- `make ota`: in about 10 s, booted from the other slot, "pending", kept 3 s later on Wi-Fi
- refused, with the WiFiKey still running: random bytes, a keyboard build, a truncated image,
  no token
- an app that aborts at boot: the bootloader went back to the previous app by itself

## Security

The sign-in guards typing on the C128; an upload is more: whoever can upload can run any code on
the WiFiKey.  On a home network over plain HTTP the password and key are the only guard; a release comes over
HTTPS from GitHub, so it is what CI built from this repository.  If the WiFiKey ever leaves a
trusted network: signed apps (`CONFIG_SECURE_SIGNED_APPS_NO_SECURE_BOOT`), so it takes only an
app signed with a key kept off the WiFiKey.  That burns no eFuses, so nothing is permanent, and a
USB flash still works.  Secure Boot v2 would burn eFuses and isn't worth it here.
