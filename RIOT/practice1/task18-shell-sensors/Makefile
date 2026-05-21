APPLICATION = task18-shell-sensors

BOARD ?= unwd-range-l1-r3

PROGRAMMER ?= jlink

USEMODULE += periph_gpio
USEMODULE += periph_i2c
USEMODULE += xtimer
USEMODULE += bme280_i2c
USEMODULE += dht
USEMODULE += opt3001
USEMODULE += shell
USEMODULE += shell_commands
USEMODULE += stdio_uart

RIOTBASE ?= $(CURDIR)/../..
DEVELHELP ?= 1
QUIET ?= 1

include $(RIOTBASE)/Makefile.include
include $(CURDIR)/../unwd-jlink.mk
