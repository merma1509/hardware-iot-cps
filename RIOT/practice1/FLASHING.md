# Flashing Unwired Range L1 R3 in WSL

## Problem

`make flash` runs **OpenOCD** (`openocd.sh`) and fails with `unable to find a matching CMSIS-DAP device`.
This board uses **SEGGER J-Link** (`JLinkExe`).

## Fix (in repo)

Each lab app `Makefile` ends with:

```makefile
include $(RIOTBASE)/Makefile.include
include $(CURDIR)/../unwd-jlink.mk
```

Pull/sync `practice1/unwd-jlink.mk` from git, then:

```bash
cd practice1/task14-bme-dht
make clean all
make flash          # should call jlink.sh, NOT openocd.sh
# or explicitly:
make flash-jlink
```

Success looks like:

```text
### Flashing via J-Link ###
... JLinkExe ...
```

## USB in WSL

```powershell
# Windows Admin
usbipd list
usbipd attach --busid <BUSID> --wsl
```

```bash
# WSL
lsusb | grep -i segger
ls /dev/ttyACM*
make term PORT=/dev/ttyACM0
```

## task10 build typos

- `SENSOR=bme` (not `gme`)
- `PROGRAMMER=jlink` (not `PGRAMMER`)

```bash
make SENSOR=bme clean all flash-jlink term
```

