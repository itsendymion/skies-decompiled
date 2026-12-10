typedef unsigned int u32;

extern u32 BootInfo_803479E0;
extern u32 FstStart_803479E4;
extern u32 FstStringStart_803479E8;
extern u32 MaxEntryNum_803479EC;

void __DVDFSInit(void) {
    u32 fst_start;
    u32 max_entry_num;

    BootInfo_803479E0 = 0x80000000;
    FstStart_803479E4 = *(u32*)(BootInfo_803479E0 + 0x38);

    fst_start = FstStart_803479E4;
    if (fst_start != 0) {
        MaxEntryNum_803479EC = *(u32*)(fst_start + 0x8);
        max_entry_num = MaxEntryNum_803479EC;
        FstStringStart_803479E8 = fst_start + max_entry_num * 0xC;
    }
}
