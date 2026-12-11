typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleSummonEnemyResult {
    u8 pad_00[0x44];
    s16 value_44;
} BattleSummonEnemyResult;

typedef struct BattleSummonEnemyObject {
    u8 pad_00[0x24];
    BattleSummonEnemyResult *result_24;
} BattleSummonEnemyObject;

typedef struct BattleSummonEnemySlot {
    u8 pad_00[4];
    u8 owner_04;
    u8 pad_05;
    s16 resource_06;
    u8 pad_08[0x18];
} BattleSummonEnemySlot;

typedef struct BattleSummonEnemyStats {
    u8 pad_00[0x56];
    s16 cost_56;
} BattleSummonEnemyStats;

typedef struct BattleSummonEnemyRecord {
    u8 pad_00[0x110];
    BattleSummonEnemyStats *stats_110;
} BattleSummonEnemyRecord;

typedef struct BattleSummonEnemyResource {
    u8 pad_00[0x18];
    s16 spawn_18;
    u8 pad_1A[0xA];
} BattleSummonEnemyResource;

extern BattleSummonEnemySlot battle_command_records[];
extern BattleSummonEnemyObject *battle_piece_tasks[];
extern s16 battle_slot_characters[];
extern BattleSummonEnemyRecord *battle_members[];
extern const BattleSummonEnemyResource enemy_moves[];

extern void *battle_enemy_config_lookup(u8 index);
extern BattleSummonEnemyRecord *arena_allocate_tracked(s32 size);
extern void battle_member_init_enemy(BattleSummonEnemyRecord *record, void *config);
extern void battle_board_place_ship_randomly(s32 slot);
extern void battle_board_create_grid_piece(s16 slot);

/* Fills the first free enemy slot with the formation's spawn. */
static inline void spawn_into(s32 slot, s32 spawn, s16 source, s16 target, s8 flag)
{
    void *config = battle_enemy_config_lookup(spawn);
    BattleSummonEnemyRecord *record;

    battle_slot_characters[slot] = spawn;
    record = arena_allocate_tracked(0x114);
    battle_members[slot] = record;
    battle_member_init_enemy(record, config);
    if (battle_piece_tasks[slot] == 0) {
        battle_board_place_ship_randomly(slot);
        battle_board_create_grid_piece(slot);
    }
    battle_command_records[source].owner_04 = slot;
    battle_piece_tasks[target]->result_24->value_44 = flag;
}

void battle_summon_enemy(s16 source, s16 target, s32 unused, s8 flag)
{
    s32 slot;
    s32 spawn;
    s16 resource;
    s16 total;
    s16 mapped;
    const BattleSummonEnemyResource *entry;

    resource = battle_command_records[source].resource_06 + 0x24;
    entry = &enemy_moves[resource];
    spawn = entry->spawn_18;
    total = 0;

    for (slot = 4; slot < 12; slot++) {
        if (total > 3000 && flag != 0x40) {
            break;
        }
        if (battle_members[slot] == 0) {
            spawn_into(slot, spawn, source, target, flag);
            return;
        }
        if (battle_piece_tasks[slot] != 0) {
            total += battle_members[slot]->stats_110->cost_56;
        }
    }

    switch (resource) {
    case 0x67:
        mapped = 0x72;
        break;
    case 0x62:
        mapped = 0x6B;
        break;
    case 0xEC:
    case 0xED:
        mapped = 0x6C;
        break;
    case 0x7C:
    case 0x7D:
        mapped = 0x73;
        break;
    case 0x40:
        mapped = 0x6E;
        break;
    case 0x41:
        mapped = 0x62;
        break;
    case 0x7B:
        mapped = 0x6B;
        break;
    case 0x6E:
    case 0x85:
        mapped = 0x70;
        break;
    case 0x68:
        mapped = 0x6A;
        break;
    case 0x55:
    case 0x56:
        mapped = 0x71;
        break;
    case 0x76:
        mapped = 0x62;
        break;
    case 0x72:
        mapped = 0x6F;
        break;
    case 0x69:
    case 0x6D:
        mapped = 0x6D;
        break;
    default:
        mapped = resource;
        break;
    }
    battle_command_records[source].resource_06 = mapped;
    battle_command_records[source].owner_04 = source;
    battle_piece_tasks[target]->result_24->value_44 = -1;
}
