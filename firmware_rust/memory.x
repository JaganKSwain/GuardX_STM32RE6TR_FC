/* STM32G473RET6 Memory Layout Configuration */
MEMORY
{
  /* 512 KB Internal Flash Memory */
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K

  /* 32 KB SRAM1 Main System RAM */
  RAM (rwx)   : ORIGIN = 0x20000000, LENGTH = 32K

  /* 16 KB SRAM2 Auxiliary Memory */
  SRAM2 (rwx) : ORIGIN = 0x20008000, LENGTH = 16K

  /* 32 KB Core Coupled RAM (CCMRAM) Zero-wait-state Execution Memory */
  CCMRAM (rwx): ORIGIN = 0x10000000, LENGTH = 32K
}

/* Store stack at top of SRAM1 */
_stack_start = ORIGIN(RAM) + LENGTH(RAM);
