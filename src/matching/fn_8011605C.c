typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct PlayerVariantFootprintEntry {
    unsigned char field_00[0x24];
    unsigned char pad_24[0x10];
    unsigned char field_34[0x60];
    unsigned char pad_94[0x10];
} PlayerVariantFootprintEntry;

typedef struct PlayerVariantFootprintResourceInput {
    unsigned char pad_00[0x4];
    u32 field_04;
} PlayerVariantFootprintResourceInput;

typedef struct PlayerVariantFootprintResource {
    unsigned char pad_00[0x8];
    u32 field_08;
    unsigned char pad_0C[0x4];
    u16 field_10;
    u16 field_12;
    unsigned char pad_14[0x4];
    f32 *field_18;
    unsigned char pad_1C[0x4];
    u32 *field_20;
} PlayerVariantFootprintResource;

typedef struct PlayerVariantFootprintState {
    unsigned char pad_00[0x38];
    f32 field_38;
    f32 field_3C;
    f32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4C;
    unsigned char pad_50[0x170];
    PlayerVariantFootprintResource *resource_1C0;
    unsigned char pad_1C4[0x4];
    PlayerVariantFootprintResourceInput *input_1C8;
} PlayerVariantFootprintState;

extern PlayerVariantFootprintEntry player_variant_records[];
extern unsigned char player_box_template[];
extern unsigned char player_floor_probe_offsets[];
extern PlayerVariantFootprintState *player_actor;

extern void words_copy_block(void *dst, const void *src, s32 size);
extern void arena_free_list0(void *resource);
extern PlayerVariantFootprintResource *collision_list_new_box(void *arg0);
extern void collision_list_update_world(PlayerVariantFootprintResource *resource);
extern void collision_list_unlink(PlayerVariantFootprintResource *resource);

/*
 * Rebuild the player's +0x1C0 resource from variant entry player_variant_records[index]
 * and place it at the player's position.
 */
void player_variant_footprint(s32 index) {
    PlayerVariantFootprintEntry *entry = &player_variant_records[index];

    /* Entry header (0x24 bytes). */
    words_copy_block(player_floor_probe_offsets, entry, 0x24);

    if (player_actor->resource_1C0 != 0) {
        collision_list_unlink(player_actor->resource_1C0);
        arena_free_list0(player_actor->resource_1C0);
        player_actor->resource_1C0 = 0;
    }

    /* 0x60-byte resource descriptor; the new resource is not null-checked. */
    words_copy_block(player_box_template, entry->field_34, 0x60);
    player_actor->resource_1C0 = collision_list_new_box(player_box_template);
    player_actor->resource_1C0->field_10 = 0x8000;
    player_actor->resource_1C0->field_12 = 0x2F;
    player_actor->resource_1C0->field_08 = player_actor->input_1C8->field_04;
    player_actor->resource_1C0->field_18[0] = player_actor->field_38;
    player_actor->resource_1C0->field_18[1] = player_actor->field_3C;
    player_actor->resource_1C0->field_18[2] = player_actor->field_40;
    player_actor->resource_1C0->field_20[0] = player_actor->field_44;
    player_actor->resource_1C0->field_20[1] = player_actor->field_48;
    player_actor->resource_1C0->field_20[2] = player_actor->field_4C;
    collision_list_update_world(player_actor->resource_1C0);
}
