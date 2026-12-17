
/* Put the address of _start into the elf headers */
ENTRY(_start)

SECTIONS
{
    /* The order in memory of your program is determined by the 
     * order of the output sections here. */
    . = 0x80000000;

    /* symbols and commands can be defined outside sections */
    banana = .;

    /* create an -->> output section <<-- called .text
     * put the contents of the section named .text.boot inside */
    .text : {
      /* anything inside here is called an output section command*/

      /* specify KEEP to prevent our boot code from being dropped
       * in link-time garbage collection. See ld manual */
      KEEP(*(.text.boot))
      /* for example here *(.text.boot) is an "input section descripotion"
       * the leading * is because we want all files. You can specify just
       * a single file's text sction by eg myfile.o(.text.*) */
      *(.text)
      *(.text.*)
    }

    .rodata : {
      *(.rodata .rodata.*)
    }

    .data : {
      *(.data .data.*)
      *(.sdata .sdata.*)
    }

    .bss (NOLOAD) : {
      /* advance the location counter to align bss to 16 bytes
       * SEMICOLON */
      . = ALIGN(16);

      /* we want out boot code to know where bss starts and ends
       * because C expects bss to be zero-init, and we need to 
       * clear it in the boot assembly.
       * eg you can write la t0, __bss_start
       * We do this by having the linker calculate the address */
       __bss_start = .;

      *(.bss .bss.*)
      *(.sbss .sbss.*)

      /* for older gcc, unitialised declarations will be emmitted as a
       * common symbol rather than in .bss */
      *(COMMON)

      /* here is bss end */
       __bss_end = .;
    }
}