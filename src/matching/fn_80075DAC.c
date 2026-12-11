typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCharacterSwitchMotionResourceHolder {
    char pad_00[8];
    void *root_08;
} BattleCharacterSwitchMotionResourceHolder;

typedef struct BattleCharacterSwitchMotionInner {
    char pad_00[2];
    s16 normal_02;
    char pad_04[2];
    s16 kind_06;
    s16 alternate_08;
    char pad_0A[0x52];
    void *value_5C;
    void *value_60;
    s16 current_64;
    f32 first_68;
    f32 second_6C;
    u32 value_70;
    char pad_74[0x78];
    u32 flags_EC;
    u32 flags_F0;
    char pad_F4[0x124];
    void *destination_218;
    char pad_21C[0xC];
    BattleCharacterSwitchMotionResourceHolder *resource_228;
} BattleCharacterSwitchMotionInner;

typedef struct BattleCharacterSwitchMotionMiddle {
    char pad_00[0x10];
    BattleCharacterSwitchMotionResourceHolder *holder_10;
    char pad_14[2];
    s16 record_16;
    char pad_18[0x34];
    BattleCharacterSwitchMotionInner *inner_4C;
} BattleCharacterSwitchMotionMiddle;

extern void battle_enemy_model_name_format(s16 kind, s16 alternate, s16 normal,
                        char *destination);
extern int battle_resource_node_name_exists(const char *name);
extern void battle_resource_node_destroy(void *state, int destroy_children);
extern int battle_enemy_model_resolve(s16 kind, s16 alternate, s16 normal,
                       void *destination);
extern int battle_model_record_read_chunk_value(void *root, void **out, u32 value_index,
                       s16 record_index);

int battle_character_switch_motion(BattleCharacterSwitchMotionMiddle *middle, u16 value, f32 first, f32 second,
                u32 flags, s16 mode, s16 field) {
    char name[0x20];
    void *value_5C;
    void *value_60 = 0;
    void *root;
    s16 value_index;
    BattleCharacterSwitchMotionInner *inner = middle->inner_4C;

    if ((u16)value == inner->current_64 &&
        (flags & 0x04000000) == 0 &&
        (inner->flags_EC & 1) == 0 &&
        (inner->flags_F0 & 0x00080000) == 0) {
        return 1;
    }

    if ((flags & 0x00080000) != 0) {
        battle_enemy_model_name_format(inner->kind_06, inner->alternate_08, inner->normal_02,
                    name);
        if (battle_resource_node_name_exists(name) == 0 && inner->resource_228 != 0) {
            battle_resource_node_destroy(inner->resource_228, 1);
        }
        battle_enemy_model_resolve(mode, field, inner->normal_02,
                    &inner->destination_218);
        root = inner->resource_228->root_08;
        value_index = 0;
    } else {
        root = middle->holder_10->root_08;
        value_index = (s16)value;
    }

    if (battle_model_record_read_chunk_value(root, &value_5C, value_index,
                    middle->record_16) == 0) {
        return 0;
    }

    if ((flags & 0x40000000) != 0 &&
        battle_model_record_read_chunk_value(root, &value_60, value_index + 1,
                    middle->record_16) == 0) {
        return 0;
    }

    inner->value_5C = value_5C;
    inner->current_64 = value;
    inner->first_68 = first;
    inner->second_6C = second;
    inner->value_70 = 0;
    inner->value_60 = value_60;
    return 1;
}
