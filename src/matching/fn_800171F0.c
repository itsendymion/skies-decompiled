typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Fn800171F0State {
    char pad_00[0xEC];
    u32 flags_EC;
} Fn800171F0State;

typedef struct Fn800171F0Owner {
    char pad_00[0x1C];
    Vec3f vector_1C;
    char pad_28[0x24];
    Fn800171F0State *state_4C;
} Fn800171F0Owner;

typedef struct Fn800171F0Object {
    char pad_00[0x24];
    Fn800171F0Owner *owner_24;
} Fn800171F0Object;

extern Fn800171F0Object *battle_character_find_by_id_or_first(u8 index);
extern void battle_vector_copy(Vec3f *source, Vec3f *destination);
extern f32 battle_distance_3d(f32 *arg0, f32 *arg1);
extern void battle_character_angle_and_scaled_vector(Vec3f *arg0, Vec3f *arg1,
                        Fn800171F0Object *arg2, Vec3f *arg3);
extern f32 lbl_80348270;
extern f32 lbl_80348280;
extern f32 lbl_80348248;

void battle_pair_distance_transform(u8 first_index, u8 second_index, Vec3f *first_output,
                 Vec3f *second_output)
{
    Fn800171F0Object *first = battle_character_find_by_id_or_first(first_index);
    Fn800171F0Object *second = battle_character_find_by_id_or_first(second_index);
    Vec3f first_position;
    Vec3f second_position;
    Vec3f transform;
    f32 distance;

    battle_vector_copy(&first->owner_24->vector_1C, &first_position);
    battle_vector_copy(&second->owner_24->vector_1C, &second_position);
    distance = battle_distance_3d(&first_position.x, &second_position.x);
    if (first->owner_24->state_4C->flags_EC & 0x00200000) {
        distance += lbl_80348280;
    } else {
        distance += lbl_80348270;
    }
    transform.x = distance;
    transform.y = lbl_80348248;
    battle_character_angle_and_scaled_vector(&transform, first_output, second,
                &first->owner_24->vector_1C);

    distance = battle_distance_3d(&first_position.x, &second_position.x);
    if (second->owner_24->state_4C->flags_EC & 0x00200000) {
        distance += lbl_80348280;
    } else {
        distance += lbl_80348270;
    }
    transform.x = distance;
    transform.y = lbl_80348248;
    battle_character_angle_and_scaled_vector(&transform, second_output, first,
                &second->owner_24->vector_1C);
}
