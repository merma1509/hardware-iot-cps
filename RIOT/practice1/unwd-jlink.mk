# Include *after* $(RIOTBASE)/Makefile.include on Unwired lab apps.
#
# boards/common/unwd pulls in openocd.inc.mk first; PROGRAMMER_FLASH is set
# with ?= there. We must override with := so "make flash" uses J-Link.

ifneq (,$(filter unwd%,$(BOARD)))

  PROGRAMMER := jlink

  include $(RIOTMAKE)/tools/jlink.inc.mk

  JLINK_DEVICE ?= STM32L151CC
  FLASH_ADDR ?= 0x08000000

  FLASHER := $(RIOTTOOLS)/jlink/jlink.sh
  DEBUGGER := $(RIOTTOOLS)/jlink/jlink.sh
  RESET := $(RIOTTOOLS)/jlink/jlink.sh
  FFLAGS ?= flash $(BINFILE)
  RESET_FLAGS ?= reset

  PROGRAMMER_FLASH := $(FLASHER) $(FFLAGS)
  PROGRAMMER_RESET := $(RESET) $(RESET_FLAGS)

  .PHONY: flash-jlink
  flash-jlink: all
	@echo "### Flashing via J-Link ###"
	$(FLASHER) $(FFLAGS)

endif
