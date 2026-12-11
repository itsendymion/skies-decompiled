typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct BattleEffectCopyTextureToCharacterEntry {
    f32 x;
    f32 y;
    f32 z;
} BattleEffectCopyTextureToCharacterEntry;

typedef struct BattleEffectCopyTextureToCharacterList {
    BattleEffectCopyTextureToCharacterEntry *entries_00;
    u32 count_04;
} BattleEffectCopyTextureToCharacterList;

typedef struct BattleEffectCopyTextureToCharacterTarget {
    u8 pad_000[0x1F4];
    BattleEffectCopyTextureToCharacterList *list_1F4;
} BattleEffectCopyTextureToCharacterTarget;

typedef struct BattleEffectCopyTextureToCharacterOwner {
    u8 pad_00[0x08];
    void *resource_08;
} BattleEffectCopyTextureToCharacterOwner;

typedef struct BattleEffectCopyTextureToCharacterPayload {
    u8 pad_00[0x08];
    BattleEffectCopyTextureToCharacterList *list_08;
    u8 pad_0C[0x40];
    void *record_4C;
    void *resource_50;
    s32 marker_54;
} BattleEffectCopyTextureToCharacterPayload;

typedef struct BattleEffectCopyTextureToCharacterObject {
    u8 pad_00[0x24];
    BattleEffectCopyTextureToCharacterPayload *payload_24;
} BattleEffectCopyTextureToCharacterObject;

typedef struct BattleEffectCopyTextureToCharacterRecord {
    BattleEffectCopyTextureToCharacterObject *object_00;
    BattleEffectCopyTextureToCharacterOwner *owner_04;
} BattleEffectCopyTextureToCharacterRecord;

typedef struct BattleEffectCopyTextureToCharacterNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleEffectCopyTextureToCharacterPayload *payload_24;
} BattleEffectCopyTextureToCharacterNode;

typedef struct {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleEffectCopyTextureToCharacterGlobals;

extern BattleEffectCopyTextureToCharacterGlobals battle_state;

extern void battle_mld_add_reference(void *resource);
extern void battle_mld_file_id_release(void *resource);
extern void arena_allocate_filled(void *slot, s32 size, s32 flags);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void arena_free_list0_clone(void *record);
extern void battle_command_task_abort_check(void *owner, u8 *state);

void battle_effect_copy_texture_to_character(BattleEffectCopyTextureToCharacterNode *node)
{
    BattleEffectCopyTextureToCharacterPayload *source;
    BattleEffectCopyTextureToCharacterPayload *payload;
    BattleEffectCopyTextureToCharacterRecord *record;
    BattleEffectCopyTextureToCharacterTarget *target;
    s16 i;

    payload = node->payload_24;
    record = payload->record_4C;
    source = record->object_00->payload_24;
    target = (BattleEffectCopyTextureToCharacterTarget *)source->record_4C;

    switch (node->state_19) {
    case 0:
        battle_mld_add_reference(record->owner_04->resource_08);
        node->state_19 = 1;
        node->payload_24->resource_50 = record->owner_04->resource_08;
        node->payload_24->marker_54 = -1;
        /* fall through */
    case 1:
        if (target->list_1F4 != 0) {
            node->state_19 = 250;
        } else {
            arena_allocate_filled(&target->list_1F4, sizeof(BattleEffectCopyTextureToCharacterList), 0);
            *target->list_1F4 = *source->list_08;
            arena_allocate_filled(target->list_1F4, source->list_08->count_04 * sizeof(BattleEffectCopyTextureToCharacterEntry), 0);
            memcpy(target->list_1F4->entries_00, source->list_08->entries_00, source->list_08->count_04 * sizeof(BattleEffectCopyTextureToCharacterEntry));
            for (i = 0; (u32)i < source->list_08->count_04; i++) {
                target->list_1F4->entries_00[i] = *payload->list_08->entries_00;
            }
            node->state_19 = 2;
        }
        break;
    case 2:
        node->state_19 = 250;
        break;
    case 249:
    case 250:
        battle_mld_file_id_release(record->owner_04->resource_08);
        arena_free_list0_clone(record);
        node->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    battle_command_task_abort_check(record->owner_04, &node->state_19);
}
