APPLICATION = task09-bme-dht

BOARD ?= unwd-range-l1-r3

# Unwired Range: RIOT board supports J-Link only (not ST-Link openocd)
PROGRAMMER ?= jlink

USEMODULE += periph_gpio
USEMODULE += periph_i2c
USEMODULE += xtimer
USEMODULE += bme280_i2c
USEMODULE += dht

RIOTBASE ?= $(CURDIR)/../..
DEVELHELP ?= 1
QUIET ?= 1

include $(RIOTBASE)/Makefile.include
include $(CURDIR)/../unwd-jlink.mk
