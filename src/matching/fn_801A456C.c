typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct SaveBuildImageFromGameResource {
    u8 pad_00[0x10];
    u8 field_10[0x16A0];
    u32 field_16B0;
    u8 field_16B4;
    u8 pad_16B5[0x33];
    f32 field_16E8;
    f32 field_16EC;
    f32 field_16F0;
    u32 field_16F4;
    u32 field_16F8;
    u32 field_16FC;
    u8 pad_1700[0x04];
    f32 field_1704;
    f32 field_1708;
    f32 field_170C;
    u32 field_1710;
    u32 field_1714;
    u32 field_1718;
    u8 pad_171C[0xC54];
    u8 field_2370[0xD58];
    u8 field_30C8[0x120];
    u8 pad_31E8[0x02];
    s16 field_31EA;
} SaveBuildImageFromGameResource;

typedef struct SaveBuildImageFromGameRouteState {
    u8 pad_00[0x04];
    u32 field_04;
    u8 field_08;
} SaveBuildImageFromGameRouteState;

typedef struct SaveBuildImageFromGameTransform {
    u8 pad_00[0x38];
    f32 field_38;
    f32 field_3C;
    f32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4C;
    u8 pad_50[0x04];
    f32 field_54;
    f32 field_58;
    f32 field_5C;
    u32 field_60;
    u32 field_64;
    u32 field_68;
} SaveBuildImageFromGameTransform;

extern u8 save_image_signature[];
extern u8 game_progress[];
extern SaveBuildImageFromGameTransform field_persistent_state;
extern SaveBuildImageFromGameRouteState party_route;
extern s8 script_byte_variables[];
extern u8 event_flag_bits[];

extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void words_copy_block(void *destination, const void *source, s32 size);

SaveBuildImageFromGameResource *save_build_image_from_game(void) {
    SaveBuildImageFromGameResource *resource;

    resource = arena_allocate_counted_flagged_list0(1, 0x3200);
    words_copy_block(resource, save_image_signature, 0x10);
    resource->field_31EA = script_byte_variables[0x32];
    words_copy_block(resource->field_10, game_progress, 0x16A0);
    resource->field_16B0 = party_route.field_04;
    resource->field_16B4 = party_route.field_08;
    resource->field_16E8 = field_persistent_state.field_38;
    resource->field_16EC = field_persistent_state.field_3C;
    resource->field_16F0 = field_persistent_state.field_40;
    resource->field_16F4 = field_persistent_state.field_44;
    resource->field_16F8 = field_persistent_state.field_48;
    resource->field_16FC = field_persistent_state.field_4C;
    resource->field_1704 = field_persistent_state.field_54;
    resource->field_1708 = field_persistent_state.field_58;
    resource->field_170C = field_persistent_state.field_5C;
    resource->field_1710 = field_persistent_state.field_60;
    resource->field_1714 = field_persistent_state.field_64;
    resource->field_1718 = field_persistent_state.field_68;
    words_copy_block(resource->field_2370, event_flag_bits, 0xD58);
    words_copy_block(resource->field_30C8, script_byte_variables, 0x120);

    return resource;
}
