# moonlander

My ZSA Moonlander layout as QMK source, built locally and flashed from the terminal, so an agent can edit it instead of me clicking through Oryx.

```sh
moonlander status          # keyboard serial, repo origin, Oryx's latest revision (JSON)
moonlander pull            # replace keymap/ with the latest Oryx revision's source
moonlander build           # compile keymap/ in Docker to /mnt/nvme8tb/moonlander/moonlander.bin
moonlander flash           # flash it with zapp; press QK_BOOT when asked
```

- `keymap/` is the source of truth: `keymap.c`, `config.h`, `rules.mk` as Oryx generates them, plus `oryx.json` naming the Oryx revision it came from.
- Builds use ZSA's QMK fork at the branch the layout was generated for (`firmware24` for QMK 24) in a Debian bookworm image with the same `arm-none-eabi-gcc` 12.2 Oryx uses. The fork clone and the firmware live under `MOONLANDER_WORK` (default `/mnt/nvme8tb/moonlander`).
- Flashing goes through [zapp](https://github.com/zsa/zapp), ZSA's CLI flasher.

## Install

```sh
scripts/install.sh
```

It links `moonlander` into `~/.local/bin`, installs zapp with cargo if it is missing and prints the one-time `sudo` line for the udev rules flashing needs on Linux.

## License

GPL-3.0
