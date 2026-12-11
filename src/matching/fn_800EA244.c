typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef float f32;

typedef struct BattleResultsDrawParchmentResource {
    s32 flags_00;
    s32 value_04;
    u32 value_08;
    s32 value_0C;
    s16 value_10;
    s16 value_12;
    s16 value_14;
    s16 value_16;
} BattleResultsDrawParchmentResource;

extern u8 *battle_results_state;
extern const f32 lbl_80349778;
extern const f32 lbl_8034978C;
extern const f32 lbl_803497AC;
extern const f32 lbl_803497EC;
extern void *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state2_default(void *arg0, void *arg1, void *arg2, void *arg3,
                        f32 value0, f32 value1, f32 value2, f32 value3);

void battle_results_draw_parchment(s16 arg0)
{
    BattleResultsDrawParchmentResource *resource;
    f32 value;
    f32 speed;

    value = lbl_803497EC;
    speed = *(f32 *)(battle_results_state + 0x4C);

    resource = (BattleResultsDrawParchmentResource *)sprite_file_find_group(battle_results_state + 0x15F8, 0);
    sprite_group_draw_quads_state2_default(resource, 0, 0, 0, lbl_803497EC, lbl_80349778, speed, lbl_8034978C);
    value += lbl_803497AC * (f32)resource->value_08;

    if (arg0 != 0) {
        resource = (BattleResultsDrawParchmentResource *)sprite_file_find_group(battle_results_state + 0x15F8, 2);
    } else {
        resource = (BattleResultsDrawParchmentResource *)sprite_file_find_group(battle_results_state + 0x15F8, 1);
    }
    sprite_group_draw_quads_state2_default(resource, 0, 0, 0, value, lbl_80349778, speed, lbl_8034978C);
    value += lbl_803497AC * (f32)resource->value_08;

    resource = (BattleResultsDrawParchmentResource *)sprite_file_find_group(battle_results_state + 0x15F8, 3);
    sprite_group_draw_quads_state2_default(resource, 0, (void *)1, (void *)1,
                value, lbl_80349778, speed, lbl_8034978C);
    value += lbl_803497AC * (f32)resource->value_08;

    resource = (BattleResultsDrawParchmentResource *)sprite_file_find_group(battle_results_state + 0x15F8, 4);
    sprite_group_draw_quads_state2_default(resource, 0, 0, 0, value, lbl_80349778, speed, lbl_8034978C);
    value += lbl_803497AC * (f32)resource->value_08;

    resource = (BattleResultsDrawParchmentResource *)sprite_file_find_group(battle_results_state + 0x15F8, 5);
    sprite_group_draw_quads_state2_default(resource, 0, 0, (void *)1,
                value, lbl_80349778, speed, lbl_8034978C);
    value += lbl_803497AC * (f32)resource->value_08;

    resource = (BattleResultsDrawParchmentResource *)sprite_file_find_group(battle_results_state + 0x15F8, 0x0B);
    sprite_group_draw_quads_state2_default(resource, 0, 0, (void *)1,
                value, lbl_80349778, lbl_8034978C, lbl_8034978C);
}
