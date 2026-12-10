typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Skill {
    u8 pad_00[0x12];
    s16 cost;
    u8 pad_14[4];
    s8 kind;
    s8 level;
    u8 pad_1A[0x16];
} Skill;

typedef struct SkillEntry {
    u8 active;
    s8 level;
    s16 cost;
    s16 id;
    u8 pad_06[2];
    const Skill *skill;
    void *text;
} SkillEntry;

typedef struct SkillMenu {
    s8 count;
    u8 field_01;
    u8 field_02;
    u8 pad_03[3];
    u8 field_06;
    u8 field_07;
    SkillEntry entries[8];
} SkillMenu;

typedef struct Character {
    u8 pad_00[0x1C];
    u32 flags;
} Character;

/* The skill table is .rodata; const lets its loads schedule across the entry stores. */
extern const Skill magic_records[];
extern void *magic_descriptions[];
extern Character *battle_members[];
extern s32 battle_turn_slot;
extern s16 *party_spirit;

extern s32 party_member_has_learned(void *member, s8 skill);
extern s32 battle_skill_menu_compare(const void *a, const void *b);
extern void game_qsort(void *base, s32 count, s32 size, s32 (*compare)(const void *, const void *));

/* s32 with no return statement: retail keeps r3 out of the post-sort
 * constant (li r4, 1), as in bound_sfx_slots_service (standing allowance); the caller
 * ignores the value. */
s32 battle_smove_list(s32 member, void *memberData, SkillMenu *menu) {
    s32 id;
    s32 count;
    s32 level;

    menu->field_01 = 0;
    count = 0;
    level = party_spirit[5];
    for (id = 0x24; id < 0x3C; id++) {
        if (party_member_has_learned(memberData, id) != 0
            && (magic_records[id].kind == 1 || magic_records[id].kind == 2)) {
            s32 need;
            menu->entries[count].id = id;
            need = magic_records[id].level;
            menu->entries[count].cost = magic_records[id].cost;
            menu->entries[count].skill = &magic_records[id];
            menu->entries[count].level = need;
            menu->entries[count].text = magic_descriptions[id];
            if (level >= need) {
                menu->entries[count].active = 1;
            } else {
                menu->entries[count].active = 0;
            }
            if (id == 0x39 && (battle_members[battle_turn_slot]->flags & 0x1000)) {
                menu->entries[count].active = 0;
            }
            count++;
        }
    }
    menu->count = count;
    for (; count < 8; count++) {
        menu->entries[count].id = -1;
        menu->entries[count].cost = 10000;
        menu->entries[count].skill = 0;
        menu->entries[count].level = -1;
        menu->entries[count].active = 0;
    }
    game_qsort(menu->entries, menu->count, sizeof(SkillEntry), battle_skill_menu_compare);
    menu->field_02 = 1;
    menu->field_06 = 0;
    menu->field_07 = 0;
}
