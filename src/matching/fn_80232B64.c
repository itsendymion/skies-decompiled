extern unsigned int __OSArenaLo_80346870;

void *fn_80232B64(unsigned int size, unsigned int alignment) {
    unsigned int alignment_minus_one = alignment - 1;
    unsigned int mask = ~alignment_minus_one;
    unsigned int start = (__OSArenaLo_80346870 + alignment_minus_one) & mask;
    unsigned int end = start + size;

    end += alignment_minus_one;
    __OSArenaLo_80346870 = mask & end;
    return (void *)start;
}
