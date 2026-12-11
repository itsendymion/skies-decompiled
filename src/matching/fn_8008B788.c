typedef signed char s8;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleAiAllPartyBeyond45PositionOwner {
    char pad_00[0x1c];
    Vec3f position;
} BattleAiAllPartyBeyond45PositionOwner;

typedef struct BattleAiAllPartyBeyond45Object {
    char pad_00[0x24];
    BattleAiAllPartyBeyond45PositionOwner *position_owner;
} BattleAiAllPartyBeyond45Object;

extern f32 lbl_80348AE0;

BattleAiAllPartyBeyond45Object *battle_character_find_by_id_or_first(s8 index);
int battle_slot_is_able(s8 index);
f32 battle_distance_3d(f32 *arg0, f32 *arg1);

/* Predicate-table entry (ai_tests[7]): returns 1 when every active
   slot 0..3 object is farther than 45 units from slot index's object. */
int battle_ai_all_party_beyond_45(int index) {
    Vec3f base_position;
    Vec3f test_position;
    int i;
    f32 threshold;
    BattleAiAllPartyBeyond45PositionOwner *position_owner;

    /* Object +0x24 -> record whose Vec3 position is at +0x1C. */
    position_owner = battle_character_find_by_id_or_first((s8)index)->position_owner;
    /* lbl_80348AE0 = 45.0f */
    threshold = lbl_80348AE0;
    base_position.x = position_owner->position.x;
    base_position.y = position_owner->position.y;
    base_position.z = position_owner->position.z;

    for (i = 0; i <= 3; i++) {
        /* Slot record present and without flags 0x2100. */
        if (battle_slot_is_able((s8)i) != 0) {
            position_owner = battle_character_find_by_id_or_first((s8)i)->position_owner;
            test_position.x = position_owner->position.x;
            test_position.y = position_owner->position.y;
            test_position.z = position_owner->position.z;
            if (battle_distance_3d(&base_position.x, &test_position.x) <= threshold) {
                return 0;
            }
        }
    }

    return 1;
}
