OUTPUT_FORMAT("elf64-littleaarch64")
OUTPUT_ARCH(aarch64)
ENTRY(main)
SECTIONS
{
  . = 0xE808C5F0;
  .text : {
    *(.text.main)
    *(.text*)
  }
  .rodata : {
    *(.rodata*)
  }
  .data : {
    *(.data*)
  }
  .bss : {
    *(.bss*)
    . = ALIGN(8);
  }
  /DISCARD/ : {
    *(.comment*) *(.note*) *(.eh_frame*) *(.ARM*) *(.plt*) *(.got*)
  }
}
