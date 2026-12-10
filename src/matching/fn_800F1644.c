typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;
typedef double f64;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct EffectEntry {
    f32 x;
    f32 y;
    f32 z;
    f32 field_0C;
    f32 field_10;
} EffectEntry;

typedef struct EffectRecord {
    s16 count;
    s16 kind;
    EffectEntry entries[3];
} EffectRecord;

extern const f64 lbl_803499F8;
extern const f32 lbl_80349A04;
extern const f32 lbl_80349A0C;
extern const f32 lbl_80349A10;

extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
/* rotation_length_vector's second parameter is really `const s32 rotation[3]` (the
   owner's rotation angles at +0x44); it is declared `Vec3 *` here. */
extern void rotation_length_vector(Vec3 *dst, Vec3 *rotation, f32 scale);
extern void *route_path_build_from_curve_record(EffectRecord *record, s32 arg1);
extern void arena_free_list0_clone(void *resource);

/* Builds a default 3-point straight path along the route's heading
   (rotation +0x44, 10 units apart) and installs it at +0x25C through
   route_path_build_from_curve_record. */
void route_path_install_default(void *owner) {
    Vec3 direction;
    EffectRecord *record = arena_allocate_counted_flagged_list0(1, 0x40);

    if (record != 0) {
        rotation_length_vector(&direction, (Vec3 *)((u8 *)owner + 0x44), lbl_80349A10);

        record->kind = 5;
        record->count = 3;

        {
            EffectEntry *entry = record->entries;
            s32 i = 0;
            do {
            entry->x = direction.x * (f32)i;
            entry->y = direction.y * (f32)i;
            entry->z = direction.z * (f32)i;
            entry->field_0C = lbl_80349A0C;
            entry->field_10 = lbl_80349A04;
                entry++;
                i++;
            } while (i < 3);
        }

        /* Size check as in route_actor_message_handler; always true for count 3. */
        if ((((record->count - 1) * 0x14) + 0x18) / 4 == 0x10) {
            void *existing = *(void **)((u8 *)owner + 0x25C);

            if (existing != 0) {
                arena_free_list0_clone(existing);
                *(void **)((u8 *)owner + 0x25C) = 0;
            }

            *(void **)((u8 *)owner + 0x25C) = route_path_build_from_curve_record(record, 1);
        }

        arena_free_list0_clone(record);
    }
}
