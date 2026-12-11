typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct AramCacheHasResourceEntry {
    s32 valid_00;
    u8 pad_04[0x1C];
} AramCacheHasResourceEntry;

extern u8 aram_cache_directory[0x204];
extern u32 aram_cache_checksum;

static inline s32 fn_8022AE04_checksum_ok(void)
{
    u32 sum;
    s32 valid;
    s32 i;

    valid = 0;
    sum = valid;
    for (i = 0; i != 0x204; i++) {
        sum += aram_cache_directory[i];
    }
    if (aram_cache_checksum == sum) {
        valid = 1;
    }
    return valid;
}

s32 aram_cache_has_resource(s32 index)
{
    s32 present = 0;

    if (fn_8022AE04_checksum_ok()) {
        present = ((AramCacheHasResourceEntry *)aram_cache_directory)[index].valid_00;
    }
    return present;
}
