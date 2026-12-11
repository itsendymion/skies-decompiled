typedef signed short s16;
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct NinjaTreeFindMaterialKeyRecord {
    s16 type;
    u8 pad_02[2];
    u32 field_04;
    u32 field_08;
    u32 field_0C;
} NinjaTreeFindMaterialKeyRecord;

typedef struct NinjaTreeFindMaterialKeyOwner {
    u8 pad_00[4];
    s16 *cursor_04;
} NinjaTreeFindMaterialKeyOwner;

typedef struct NinjaTreeFindMaterialKeyNode NinjaTreeFindMaterialKeyNode;

struct NinjaTreeFindMaterialKeyNode {
    u32 flags_00;
    NinjaTreeFindMaterialKeyOwner *owner_04;
    u8 pad_08[0x24];
    NinjaTreeFindMaterialKeyNode *child_2C;
    NinjaTreeFindMaterialKeyNode *child_30;
};

extern NinjaTreeFindMaterialKeyRecord *ninja_find_chunk_in_range(s16 *cursor, s16 minimum, s16 maximum);

#define SWAP_U32(value) \
    (((value) >> 24) | (((value) >> 8) & 0x0000FF00) | \
     (((value) << 8) & 0x00FF0000) | ((value) << 24))

NinjaTreeFindMaterialKeyNode *ninja_tree_find_material_key(NinjaTreeFindMaterialKeyNode *node, u32 key)
{
    NinjaTreeFindMaterialKeyNode *result = 0;
    NinjaTreeFindMaterialKeyRecord *record;
    u32 value;

    if (node != 0) {
        if (node->owner_04 != 0) {
            record = ninja_find_chunk_in_range(node->owner_04->cursor_04, 0x14, 0x17);
            if (record != 0) {
                value = 0;
                switch ((u8)record->type) {
                case 0x14:
                    value = SWAP_U32(record->field_04) & 0xFFFFFF;
                    break;
                case 0x15:
                case 0x16:
                    value = SWAP_U32(record->field_08) & 0xFFFFFF;
                    break;
                case 0x17:
                    value = SWAP_U32(record->field_0C) & 0xFFFFFF;
                    break;
                }

                if (value == key) {
                    result = node;
                }
            }
        }

        if (result == 0 && node->child_30 != 0) {
            result = ninja_tree_find_material_key(node->child_30, key);
        }
        if (result == 0 && node->child_2C != 0) {
            result = ninja_tree_find_material_key(node->child_2C, key);
        }
    }

    return result;
}
