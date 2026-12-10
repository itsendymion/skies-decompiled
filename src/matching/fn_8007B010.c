typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Skill {
    u8 pad_00[0x11];
    s8 category;
    s16 cost;
    u8 pad_14[5];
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
    s8 selected;
    s8 available;
    u8 pad_03[3];
    u8 state;
    u8 flags;
    SkillEntry entries[8];
} SkillMenu;

typedef struct Character {
    u8 pad_00[0xFE];
    s8 field_FE;
} Character;

extern u8 game_progress[];
/* The skill table is .rodata: reading it through a const object lets its loads
 * schedule across the entry stores, as retail does (lbz level; stw skill; lha cost). */
extern const Skill magic_records[];
extern void *magic_descriptions[];
extern Character *battle_members[];
extern s32 battle_turn_slot;
extern s16 *party_spirit;

extern s32 party_member_has_learned(u8 *member, s8 skill);
extern s32 battle_skill_menu_compare(const void *a, const void *b);
extern void game_qsort(void *base, s32 count, s32 size, s32 (*compare)(const void *, const void *));

static inline s32 HasSkillInCategory(u8 *member, s32 category) {
    s32 id;
    for (id = 0; id < 0x24; id++) {
        if (party_member_has_learned(member, id) != 0 && magic_records[id].category == category) {
            return 1;
        }
    }
    return 0;
}

void battle_skill_menu_fill(SkillMenu *menu) {
    s32 kind;
    s32 id;
    s32 category;
    s32 count;
    s32 level;
    u8 *member;
    s32 candidate;

    menu->available = 0;
    member = game_progress + (s8)game_progress[battle_turn_slot + 0x328] * 0x5C;
    for (category = 0; category < 6; category++) {
        if (HasSkillInCategory(member, category)) {
            menu->available |= 1 << category;
        }
    }

    candidate = menu->selected;
    for (;;) {
        if (menu->available & (1 << (candidate - 3))) {
            menu->selected = candidate;
            break;
        }
        candidate++;
        if (candidate > 8) {
            candidate = 3;
        }
    }

    kind = menu->selected - 3;
    level = party_spirit[5];
    for (id = count = 0; id < 0x24; id++) {
        if (party_member_has_learned(member, id) != 0 && magic_records[id].category == kind) {
            s32 need;
            menu->entries[count].id = id;
            need = magic_records[id].level;
            menu->entries[count].skill = &magic_records[id];
            menu->entries[count].cost = magic_records[id].cost;
            menu->entries[count].level = need;
            menu->entries[count].text = magic_descriptions[id];
            if (level >= need && battle_members[battle_turn_slot]->field_FE > 0) {
                menu->entries[count].active = 1;
            } else {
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
    menu->state = 0;
    menu->flags = 0;
}
