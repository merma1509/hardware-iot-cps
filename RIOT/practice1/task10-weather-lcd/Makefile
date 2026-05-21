APPLICATION = task10-weather-lcd

BOARD ?= unwd-range-l1-r3
PROGRAMMER ?= jlink

# Sensor: bme (default) or dht
SENSOR ?= bme

USEMODULE += hd44780
USEMODULE += periph_gpio
USEMODULE += periph_i2c
USEMODULE += xtimer
USEMODULE += stdio_uart

ifeq ($(SENSOR),dht)
  USEMODULE += dht
else
  USEMODULE += bme280_i2c
endif

RIOTBASE ?= $(CURDIR)/../..
DEVELHELP ?= 1
QUIET ?= 1

# SENSOR=bme or SENSOR=dht (not "gme")
CFLAGS += -DSENSOR_$(SENSOR)=1

include $(RIOTBASE)/Makefile.include
include $(CURDIR)/../unwd-jlink.mk
