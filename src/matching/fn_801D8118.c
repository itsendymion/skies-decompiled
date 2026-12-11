typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct SpriteGroupDrawTemporaryRecord {
    s32 type_00;
    s16 field_04;
    s16 field_06;
    f32 value_08;
} SpriteGroupDrawTemporaryRecord;

extern void *arena_allocate_tracked(s32 size);
extern void arena_free_list0_clone(void *object);
extern void sprite_group_draw_through_ring(s32 arg0, SpriteGroupDrawTemporaryRecord *record, s32 arg2,
                        s32 arg3, s32 arg4, f32 arg5, f32 arg6, f32 arg7);

void sprite_group_draw_temporary(s32 arg0, s16 field_04, s16 field_06, s32 arg3, s32 arg4,
                 s32 arg5, f32 value_1, f32 value_2, f32 value_3,
                 f32 value_4) {
    SpriteGroupDrawTemporaryRecord *record = arena_allocate_tracked(0xC);

    record->field_04 = field_04;
    record->field_06 = field_06;
    record->type_00 = 0x23;
    record->value_08 = value_2;
    sprite_group_draw_through_ring(arg0, record, arg3, arg4, arg5, value_1, value_3, value_4);
    arena_free_list0_clone(record);
}
