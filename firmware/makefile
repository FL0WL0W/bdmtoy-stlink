
# I use several gcc toolchains depending on what I do. You should be able to just comment out this and use the default
# Keep in mind that -O2 us quite agressive and has caused me a lot of trouble with some. You might want to go down to -O1 at the expense of a slightly slower adapter
GCCPATH ?=
BASENAME ?= arm-none-eabi
BOARD ?= original
OBJDIR = obj
BINDIR = bin
ifeq ($(BOARD),stlink)
DEVFLAGS += -DBDMTOY_STLINK
OBJDIR = obj/stlink
BINDIR = bin/stlink
endif

CC=$(GCCPATH)$(BASENAME)-gcc
CPP=$(GCCPATH)$(BASENAME)-c++
LD=$(GCCPATH)$(BASENAME)-ld
OBJCOPY=$(GCCPATH)$(BASENAME)-objcopy
SIZE=$(GCCPATH)$(BASENAME)-size
GDB=$(GCCPATH)$(BASENAME)-gdb

TARGPROC=-mcpu=cortex-m3 -mthumb

SHAREDC=-ffunction-sections -O1 -Wall -nostartfiles -g3 -gdwarf-2

# Include development makefile if present
# -include ../.private/firmdevflags

# Some of the library code is using if flags
CODEFLAGS=-DSTM32F103C8 -DSTM32F10X_MD -DUSE_STDPERIPH_DRIVER -D__ASSEMBLY__ $(DEVFLAGS) 

HEADERPATHS=\
	-ISyssup/CMSIS/Device/ST/STM32F10x \
	-ISyssup/STM32F10x_StdPeriph_Driver/inc \
	-ISyssup/CMSIS/Include \
	-ISyssup/CMSIS \
	-ISyssup/CMSIS/Device \
	-IUSB \
	-ISyssup/STM32F10x_StdPeriph_Driver \
	-ISyssup/STM32_USB-FS-Device_Driver/inc \
	-ISyssup/CMSIS/Device/ST \
	-ISyssup/STM32_USB-FS-Device_Driver

CFLAGS= $(TARGPROC) $(SHAREDC) -std=gnu99 $(CODEFLAGS) $(HEADERPATHS)

.PHONY: all flash debug

all : firmware

flash : all
debug : startdebug

TAPOBJS=\
	$(OBJDIR)/TAP_shared.o \
	$(OBJDIR)/TAP_lowlev.o \
	$(OBJDIR)/BDMs_high.o \
	$(OBJDIR)/BDMs_low.o \
	$(OBJDIR)/BDMn_high.o \
	$(OBJDIR)/BDMn_low.o \
	$(OBJDIR)/BDMo_high.o \
	$(OBJDIR)/BDMo_low.o \
	$(OBJDIR)/JTAG_high.o \
	$(OBJDIR)/NEXUS_high.o \
	$(OBJDIR)/UARTMON_high.o

SYSOBJS=\
	$(OBJDIR)/startup_stm32f10x_md.o \
	$(OBJDIR)/system_stm32f10x.o \
	$(OBJDIR)/misc.o \
	$(OBJDIR)/stm32f10x_adc.o \
	$(OBJDIR)/stm32f10x_bkp.o \
	$(OBJDIR)/stm32f10x_can.o \
	$(OBJDIR)/stm32f10x_cec.o \
	$(OBJDIR)/stm32f10x_crc.o \
	$(OBJDIR)/stm32f10x_dac.o \
	$(OBJDIR)/stm32f10x_dbgmcu.o \
	$(OBJDIR)/stm32f10x_dma.o \
	$(OBJDIR)/stm32f10x_exti.o \
	$(OBJDIR)/stm32f10x_flash.o \
	$(OBJDIR)/stm32f10x_fsmc.o \
	$(OBJDIR)/stm32f10x_gpio.o \
	$(OBJDIR)/stm32f10x_i2c.o \
	$(OBJDIR)/stm32f10x_iwdg.o \
	$(OBJDIR)/stm32f10x_pwr.o \
	$(OBJDIR)/stm32f10x_rcc.o \
	$(OBJDIR)/stm32f10x_rtc.o \
	$(OBJDIR)/stm32f10x_sdio.o \
	$(OBJDIR)/stm32f10x_spi.o \
	$(OBJDIR)/stm32f10x_tim.o \
	$(OBJDIR)/stm32f10x_usart.o \
	$(OBJDIR)/stm32f10x_wwdg.o

USBOBJS=\
	$(OBJDIR)/usb_core.o \
	$(OBJDIR)/usb_init.o \
	$(OBJDIR)/usb_int.o \
	$(OBJDIR)/usb_mem.o \
	$(OBJDIR)/usb_regs.o \
	$(OBJDIR)/usb_sil.o \
	$(OBJDIR)/hw_config.o \
	$(OBJDIR)/stm32_it.o \
	$(OBJDIR)/usb_desc.o \
	$(OBJDIR)/usb_istr.o \
	$(OBJDIR)/usb_prop.o \
	$(OBJDIR)/usb_pwr.o

ALLOBJS=\
	$(OBJDIR)/main.o \
	$(OBJDIR)/SupportFuncs.o \
	$(OBJDIR)/syscalls.o \
	$(OBJDIR)/printf.o \
	$(SYSOBJS) \
	$(USBOBJS) \
	$(TAPOBJS)


# Interface objects
$(OBJDIR)/TAP_shared.o : TAP/TAP_shared.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/TAP_lowlev.o : TAP/TAP_lowlev.s
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/BDMs_high.o : TAP/BDM_HC12/BDMs_high.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/BDMs_low.o : TAP/BDM_HC12/BDMs_low.s
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/BDMn_high.o : TAP/BDM_NEW/BDMn_high.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/BDMn_low.o : TAP/BDM_NEW/BDMn_low.s
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/BDMo_high.o : TAP/BDM_OLD/BDMo_high.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/BDMo_low.o : TAP/BDM_OLD/BDMo_low.s
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/JTAG_high.o : TAP/JTAG/JTAG_high.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/NEXUS_high.o : TAP/NEXUS/NEXUS_high.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/UARTMON_high.o : TAP/UART_MON/UARTMON_high.c
	@$(CC) $(CFLAGS) -c $< -o $@


# Misc / main code
$(OBJDIR)/main.o : main.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/SupportFuncs.o : SupportFuncs.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/printf.o : Syssup/stdio/printf.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/syscalls.o : Syssup/syscalls/syscalls.c
	@$(CC) $(CFLAGS) -c $< -o $@


# System objects
$(OBJDIR)/startup_stm32f10x_md.o : Syssup/CMSIS/Device/ST/STM32F10x/startup_stm32f10x_md.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/system_stm32f10x.o : Syssup/CMSIS/Device/ST/STM32F10x/system_stm32f10x.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR)/misc.o : Syssup/STM32F10x_StdPeriph_Driver/src/misc.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_adc.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_adc.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_bkp.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_bkp.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_can.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_can.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_cec.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_cec.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_crc.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_crc.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_dac.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_dac.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_dbgmcu.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_dbgmcu.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_dma.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_dma.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_exti.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_exti.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_flash.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_flash.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_fsmc.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_fsmc.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_gpio.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_gpio.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_i2c.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_i2c.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_iwdg.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_iwdg.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_pwr.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_pwr.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_rcc.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_rcc.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_rtc.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_rtc.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_sdio.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_sdio.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_spi.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_spi.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_tim.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_tim.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_usart.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_usart.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32f10x_wwdg.o : Syssup/STM32F10x_StdPeriph_Driver/src/stm32f10x_wwdg.c
	@$(CC) $(CFLAGS) -c $< -o $@

# USB objects
$(OBJDIR)/usb_core.o : Syssup/STM32_USB-FS-Device_Driver/src/usb_core.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/usb_init.o : Syssup/STM32_USB-FS-Device_Driver/src/usb_init.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/usb_int.o : Syssup/STM32_USB-FS-Device_Driver/src/usb_int.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/usb_mem.o : Syssup/STM32_USB-FS-Device_Driver/src/usb_mem.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/usb_regs.o : Syssup/STM32_USB-FS-Device_Driver/src/usb_regs.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/usb_sil.o : Syssup/STM32_USB-FS-Device_Driver/src/usb_sil.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR)/hw_config.o : USB/hw_config.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/stm32_it.o : USB/stm32_it.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/usb_desc.o : USB/usb_desc.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/usb_istr.o : USB/usb_istr.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/usb_prop.o : USB/usb_prop.c
	@$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/usb_pwr.o : USB/usb_pwr.c
	@$(CC) $(CFLAGS) -c $< -o $@


$(ALLOBJS): | $(OBJDIR)
firmware: | $(BINDIR)
ifeq ($(BOARD),stlink)
$(OBJDIR)/BDMn_high.o $(OBJDIR)/TAP_shared.o: TAP/BDM_NEW/stlink_pins.h
endif

$(OBJDIR) $(BINDIR):
	mkdir -p $@

firmware : $(ALLOBJS)
	@$(CC) $(TARGPROC) $(SHAREDC) -Wl,-Map=$(BINDIR)/firmware.map -Wl,--gc-sections -Wl,-Tlink.ld -o $(BINDIR)/firmware.elf $(ALLOBJS)
	@$(OBJCOPY) -O binary $(BINDIR)/firmware.elf $(BINDIR)/firmware.bin
	@$(OBJCOPY) -O ihex $(BINDIR)/firmware.elf $(BINDIR)/firmware.hex
	@$(SIZE) -B $(BINDIR)/firmware.elf

flash :
	openocd -c "set BDMTOY_ELF $(BINDIR)/firmware.elf" -f "flash.cfg"

startdebug :
	@$(GDB)
	openocd -f "debug.cfg"



clean :
	@echo Cleaning..
	@rm -f $(OBJDIR)/*.o
	@rm -f $(BINDIR)/*.elf
	@rm -f $(BINDIR)/*.bin
	@rm -f $(BINDIR)/*.hex
