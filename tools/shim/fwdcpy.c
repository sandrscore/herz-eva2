/* memcpy that copies forwards, one byte at a time, for the original 32-bit EE assemblers.
 *
 * gas 2.10 (md_convert_frag in tc-mips.c) moves instructions down with memcpy on overlapping
 * regions. That worked with the C library of 2000, which copied forwards. Current glibc copies
 * some sizes and alignments backwards, which turned the "lui" of a symbol load into the "lw"
 * that follows it. tools/cc.sh preloads this library when it runs the assembler.
 *
 * Build (needs a 32-bit gcc, for example in the ps2dev distrobox):
 *   gcc -m32 -O1 -fno-tree-loop-distribute-patterns -fno-stack-protector -shared -fPIC \
 *       -nostdlib -s -o tools/shim/fwdcpy.so tools/shim/fwdcpy.c
 */
void *memcpy(void *dst, const void *src, unsigned int n)
{
    volatile unsigned char *d = dst;
    const unsigned char *s = src;

    while (n--) {
        *d++ = *s++;
    }
    return dst;
}
