typedef signed char s8;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct BattleAiAnyParty30AwayPositionOwner {
    char pad_00[0x1c];
    Vec3f position;
} BattleAiAnyParty30AwayPositionOwner;

typedef struct BattleAiAnyParty30AwayObject {
    char pad_00[0x24];
    BattleAiAnyParty30AwayPositionOwner *position_owner;
} BattleAiAnyParty30AwayObject;

extern f32 lbl_80348AE4;

BattleAiAnyParty30AwayObject *battle_character_find_by_id_or_first(s8 index);
int battle_slot_is_able(s8 index);
f32 battle_distance_3d(f32 *arg0, f32 *arg1);

/* Predicate-table entry (ai_tests[8]): returns 1 when any active
   slot 0..3 object is at least 30 units from slot index's object. */
int battle_ai_any_party_30_away(int index) {
    Vec3f base_position;
    Vec3f test_position;
    int i;
    f32 threshold;
    BattleAiAnyParty30AwayPositionOwner *position_owner;

    /* Object +0x24 -> record whose Vec3 position is at +0x1C. */
    position_owner = battle_character_find_by_id_or_first((s8)index)->position_owner;
    /* lbl_80348AE4 = 30.0f */
    threshold = lbl_80348AE4;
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
            if (battle_distance_3d(&base_position.x, &test_position.x) >= threshold) {
                return 1;
            }
        }
    }

    return 0;
}
