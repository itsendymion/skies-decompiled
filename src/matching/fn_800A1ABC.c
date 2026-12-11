typedef unsigned int u32;

typedef struct EffectParameterAddressList {
    u32 count;
    u32 values[];
} EffectParameterAddressList;

typedef struct EffectParameterAddressInner {
    char pad_0[0x10];
    EffectParameterAddressList *list;
} EffectParameterAddressInner;

typedef struct EffectParameterAddressRoot {
    char pad_0[0x1c8];
    EffectParameterAddressInner *inner;
} EffectParameterAddressRoot;

/* Returns &values[index] of the effect input's count-prefixed list
 * (root +0x1C8 -> +0x10), or null when index >= count. */
void *effect_parameter_address(EffectParameterAddressRoot *root, u32 index) {
    EffectParameterAddressList *list = root->inner->list;

    if (index >= list->count) {
        return 0;
    }

    return &list->values[index];
}
