CROSS   = aarch64-linux-gnu

CC      = clang --target=$(CROSS)
AS      = clang --target=$(CROSS)
LD      = ld.lld
OBJCOPY = llvm-objcopy

CFLAGS  = -Os -march=armv8-a -ffreestanding -fno-stack-protector -fno-pic -fno-pie -mcmodel=large
ASFLAGS = --target=$(CROSS) -c

# helpers for Kbuild, taken from Linux
include Makefile.kbuild
ifndef mixed-build
ifndef config-build
# end of helpers for Kbuild

export CC AS
export KBUILD_CFLAGS := $(CFLAGS)
export KBUILD_AFLAGS := $(ASFLAGS)

all: payload.bin

payload.bin: payload.elf
	$(OBJCOPY) -O binary $< $@
	@echo "Payload built successfully!"
	@ls -lh payload.bin

payload.elf: arch/arm64/linker.lds built-in.a
	$(LD) -T arch/arm64/linker.lds -o $@ --whole-archive built-in.a

arch/arm64/linker.lds: arch/arm64/linker.lds.S
	$(CC) -E -P -x c -include include/generated/autoconf.h $< -o $@

PHONY += built-in.a
built-in.a: $(build-dir)

PHONY += $(build-dir)
$(build-dir):
	$(Q)$(MAKE) $(build)=$@ need-builtin=1 need-modorder=1 $(single-goals)

CLEAN_FILES += payload.bin payload.elf

MRPROPER_FILES += include/config include/generated \
		  .config .config.old

mrproper-dirs      := $(addprefix _mrproper_,scripts)

PHONY += $(mrproper-dirs) mrproper
$(mrproper-dirs):
	$(Q)$(MAKE) $(clean)=$(patsubst _mrproper_%,%,$@)

mrproper: clean $(mrproper-dirs)
	$(call cmd,rmfiles)

clean: private rm-files := $(CLEAN_FILES)
mrproper: private rm-files := $(MRPROPER_FILES)

clean-dirs := $(addprefix _clean_, $(clean-dirs))
PHONY += $(clean-dirs) clean
$(clean-dirs):
	$(Q)$(MAKE) $(clean)=$(patsubst _clean_%,%,$@)

clean: $(clean-dirs)
	$(call cmd,rmfiles)
	@find . $(RCS_FIND_IGNORE) \
		\( -name '*.[oad]' -o -name '.*.cmd' \
		   -o -name '*.lex.c' -o -name '*.tab.[ch]' \
		\) -type f -print \
		| xargs rm -rf

.PHONY: clean

quiet_cmd_rmfiles = $(if $(wildcard $(rm-files)),CLEAN   $(wildcard $(rm-files)))
      cmd_rmfiles = rm -rf $(rm-files)

endif # config-build
endif # mixed-build

PHONY += FORCE
FORCE:

.PHONY: $(PHONY)
