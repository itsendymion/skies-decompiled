typedef unsigned long size_t;

typedef struct RomSection {
    const void* romOfs;
    void* virtualOfs;
    size_t size;
} RomSection;

typedef struct BssSection {
    void* virtualOfs;
    size_t size;
} BssSection;

extern RomSection _rom_copy_info[];
extern BssSection _bss_init_info[];

extern void* memcpy(void* dst, const void* src, size_t size);
extern void* memset(void* dst, int value, size_t size);
extern void __flush_cache(void* dst, size_t size);

inline void __copy_rom_section(void* dst, const void* src, size_t size)
{
    if (size && dst != src) {
        memcpy(dst, src, size);
        __flush_cache(dst, size);
    }
}

inline void __init_bss_section(void* dst, size_t size)
{
    if (size) {
        memset(dst, 0, size);
    }
}

__declspec(section ".init") static void __init_data(void)
{
    RomSection* rs;
    BssSection* bs;

    rs = _rom_copy_info;
    while (1) {
        if (rs->size == 0) {
            break;
        }

        __copy_rom_section(rs->virtualOfs, rs->romOfs, rs->size);
        rs++;
    }

    bs = _bss_init_info;
    while (1) {
        if (bs->size == 0) {
            break;
        }

        __init_bss_section(bs->virtualOfs, bs->size);
        bs++;
    }
}
