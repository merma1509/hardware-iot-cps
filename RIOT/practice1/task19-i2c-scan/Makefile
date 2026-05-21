APPLICATION = task19-i2c-scan

BOARD ?= unwd-range-l1-r3

PROGRAMMER ?= jlink

USEMODULE += periph_i2c
USEMODULE += stdio_uart

RIOTBASE ?= $(CURDIR)/../..
DEVELHELP ?= 1
QUIET ?= 1

include $(RIOTBASE)/Makefile.include
include $(CURDIR)/../unwd-jlink.mk
