# moonlander

Keep a ZSA Moonlander layout as QMK source in git, build it locally and flash it from the terminal. Made so a coding agent (or you, in an editor) can change the layout instead of clicking through Oryx.

```sh
moonlander status          # connected keyboard, the repo's Oryx origin, Oryx's latest revision (JSON)
moonlander pull            # replace keymap/ with an Oryx revision's QMK source
moonlander build           # compile keymap/ in Docker to moonlander.bin
moonlander flash           # flash it with zapp; press QK_BOOT or the reset pinhole when asked
```

Every command prints JSON on stdout and errors on stderr.

## How it works

- `pull` reads your layout id from the keyboard's serial (Oryx firmware sets it to `layout/revision`), asks Oryx's public GraphQL API for that revision and unpacks its QMK source into `keymap/`, with `keymap/oryx.json` naming the revision it came from.
- `build` compiles against [ZSA's QMK fork](https://github.com/zsa/qmk_firmware) at the branch the layout was generated for (`firmware24` for QMK 24), in a Debian bookworm image with the same `arm-none-eabi-gcc` 12.2 Oryx uses. The first build clones the fork and builds the image; later builds take seconds.
- `flash` hands the firmware to [zapp](https://github.com/zsa/zapp), ZSA's CLI flasher.

Once you edit `keymap/` by hand, Oryx no longer describes your firmware: flashing from Oryx, Keymapp or `zapp update` puts the Oryx version back.

## Use it for your own layout

1. Fork this repo (`keymap/` holds my layout as an example).
2. `scripts/install.sh`: links `moonlander` into `~/.local/bin`, installs zapp with cargo if missing and prints the one-time `sudo` line for the udev rules flashing needs on Linux.
3. With your Oryx-flashed Moonlander plugged in: `moonlander pull`, or `moonlander pull --layout <id>` with the id from your Oryx URL.
4. Edit, `moonlander build`, commit, `moonlander flash`.

Requirements: Python 3.10+, Docker, git, and cargo for zapp. The fork clone, image context and firmware live in `$MOONLANDER_WORK` (default `~/.local/share/moonlander`, about 1.2 GB plus a 1.1 GB image).

Status: alpha, Moonlander Mark I only, tested on Arch Linux.

## License

GPL-3.0
