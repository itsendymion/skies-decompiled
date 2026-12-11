typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct Vec3f {
    float x;
    float y;
    float z;
} Vec3f;

typedef struct BattleCharacterPlacementPointsValue {
    char pad_00[0x0C];
    char value_0C;
} BattleCharacterPlacementPointsValue;

typedef struct BattleCharacterPlacementPointsInner {
    char pad_00[0x10];
    BattleCharacterPlacementPointsValue *value_10;
} BattleCharacterPlacementPointsInner;

typedef struct BattleCharacterPlacementPointsObject {
    char pad_00[0x24];
    BattleCharacterPlacementPointsInner *inner_24;
} BattleCharacterPlacementPointsObject;

extern BattleCharacterPlacementPointsObject *battle_character_find_by_id_or_first(s8 index);
extern s8 battle_name_classify_six_pairs(const char *value);
extern void keyframe_ring_sample_by_angle(Vec3f *values, s16 count, Vec3f *output, float angle);
extern void battle_object_local_to_world(Vec3f *input, Vec3f *output, BattleCharacterPlacementPointsObject *object);
extern unsigned char battle_placement_points[];

int battle_character_placement_points(s8 index, Vec3f *first_output, Vec3f *second_output, float angle)
{
    unsigned char *table = battle_placement_points;
    BattleCharacterPlacementPointsObject *object = battle_character_find_by_id_or_first(index);
    Vec3f first;
    Vec3f second;
    s8 category;

    category = battle_name_classify_six_pairs(&object->inner_24->value_10->value_0C);

    if (category < 0) {
        return 0;
    }

    switch (category) {
    default:
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0x90), 4, &first, angle);
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0xC0), 4, &second, angle);
        break;
    case 1:
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0xF0), 5, &first, angle);
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0x12C), 5, &second, angle);
        break;
    case 2:
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0x168), 4, &first, angle);
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0x198), 4, &second, angle);
        break;
    case 3:
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0x1C8), 4, &first, angle);
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0x1F8), 4, &second, angle);
        break;
    case 4:
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0x228), 4, &first, angle);
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0x258), 4, &second, angle);
        break;
    case 5:
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0x288), 4, &first, angle);
        keyframe_ring_sample_by_angle((Vec3f *)(table + 0x2B8), 4, &second, angle);
        break;
    }

    battle_object_local_to_world(&first, first_output, object);
    battle_object_local_to_world(&second, second_output, object);
    return 1;
}
