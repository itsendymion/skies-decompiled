typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleStatusWindowCreateOrResetSlot {
    char pad0[4];
    s16 index;
    char pad6[0x1E];
} BattleStatusWindowCreateOrResetSlot;

typedef struct BattleStatusWindowCreateOrResetObj {
    s32 flags;
    s32 active;
    s32 value8;
    float valueC;
    s16 index;
    s16 value12;
    char pad14[4];
    s32 value18;
    s32 value1C;
    float value20;
    char pad24[4];
    s32 value28;
    s32 value2C;
    char pad30[0x1A];
    s16 value4A;
    char pad4C[0x1C];
    float value68;
    char pad6C[2];
    s16 value6E;
    s16 other_count;
    s16 value72;
    void *value74;
    char pad78[0x38];
    BattleStatusWindowCreateOrResetSlot slots[9];
    void *owner;
    s16 kind;
    char pad1FA[0xA];
} BattleStatusWindowCreateOrResetObj;

typedef struct BattleStatusWindowCreateOrResetOwner {
    char pad0[0x19];
    u8 active19;
    char pad1A[0xA];
    BattleStatusWindowCreateOrResetObj *obj;
} BattleStatusWindowCreateOrResetOwner;

typedef struct BattleStatusWindowCreateOrResetRecord {
    char pad0[0x14];
    s32 value14;
    s32 value18;
} BattleStatusWindowCreateOrResetRecord;

extern BattleStatusWindowCreateOrResetObj *battle_status_windows[];
extern BattleStatusWindowCreateOrResetRecord *battle_members[];
extern s16 battle_slot_characters[];
extern void *task_layer4;
extern void *battle_debug_root;

extern BattleStatusWindowCreateOrResetOwner *task_set_task(void *pool, void (*callback)(void *));
extern void arena_allocate_filled(void *out, s32 size, s32 arg2);
extern void *battle_member_find_secondary_texture(s8 index, s16 *result_out);
extern float battle_character_height_above_position(u8 index, float *position);
extern void battle_status_window_task(void *);
extern void *memset(void *, int, unsigned long);

static inline void count_other_objects(BattleStatusWindowCreateOrResetObj *obj, s16 index) {
    s32 i;
    s32 self = index;
    BattleStatusWindowCreateOrResetObj **table;

    obj->other_count = 0;
    for (i = 0, table = battle_status_windows; i < 12; table++, i++) {
        if (i != self && *table != 0) {
            obj->other_count++;
        }
    }
}

void battle_status_window_create_or_reset(s16 index) {
    BattleStatusWindowCreateOrResetOwner *owner;
    BattleStatusWindowCreateOrResetObj *obj;
    float position[4];

    if (battle_status_windows[index] == 0) {
        owner = task_set_task(task_layer4, battle_status_window_task);
        arena_allocate_filled(&owner->obj, 0x204, 0);
        battle_status_windows[index] = owner->obj;
    } else {
        owner = battle_status_windows[index]->owner;
        memset(owner->obj, 0, 0x204);
        owner->active19 = 0;
    }

    obj = owner->obj;
    obj->owner = owner;
    obj->value4A = 0;
    obj->value8 = 1;
    obj->index = index;
    obj->active = 0;
    obj->value12 = 1;
    obj->valueC = -1.1f;
    obj->value6E = 0xFF;
    obj->flags &= ~0x40000000;

    if (battle_debug_root == 0) {
        obj->value2C = battle_members[index]->value18;
        obj->value28 = battle_members[index]->value14;
        obj->value20 = (float)battle_members[index]->value14;
        obj->value68 = battle_character_height_above_position(index, position);
    } else {
        obj->value2C = 0xFF;
        obj->value28 = 0xFF;
        obj->value20 = 255.0f;
        obj->value68 = 10.0f;
    }

    obj->value18 = 0;
    obj->value1C = 0;
    obj->value74 = battle_member_find_secondary_texture(index, &obj->value72);

    if (index < 4) {
        obj->kind = 1;
    } else if (battle_slot_characters[index] < 0x80) {
        obj->kind = 2;
    } else {
        obj->kind = 3;
    }

    obj->slots[0].index = index;
    obj->slots[1].index = index;
    obj->slots[2].index = index;
    obj->slots[3].index = index;
    obj->slots[4].index = index;
    obj->slots[5].index = index;
    obj->slots[6].index = index;
    obj->slots[7].index = index;
    obj->slots[8].index = index;

    count_other_objects(obj, index);
}
