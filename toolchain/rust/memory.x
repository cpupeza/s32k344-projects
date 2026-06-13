/* S32K344 memory map
 *
 * Flash: 4 MB at 0x0040_0000 (code flash, block 0 + 1)
 * SRAM:  512 KB — SRAM0 (192 KB) + SRAM1 (320 KB)
 *
 * Simple flat layout — no HSE, no multi-core split.
 * Adjust ORIGIN/LENGTH when you add a bootloader or use the HSE region.
 */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00400000, LENGTH = 4096K
    RAM   (rwx) : ORIGIN = 0x20400000, LENGTH = 512K
}
