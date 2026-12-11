typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleEffectBroadcastToRelatedRecord {
    u8 kind_00;
    u8 pad_01[0x59];
    u8 kind_5A;
    u8 pad_5B[0x91];
    s32 flags_EC;
} BattleEffectBroadcastToRelatedRecord;

typedef struct BattleEffectBroadcastToRelatedPayload {
    u8 pad_00[0x4C];
    BattleEffectBroadcastToRelatedRecord *record_4C;
} BattleEffectBroadcastToRelatedPayload;

typedef struct BattleEffectBroadcastToRelatedNode {
    u8 pad_00[0x24];
    BattleEffectBroadcastToRelatedPayload *payload_24;
} BattleEffectBroadcastToRelatedNode;

extern BattleEffectBroadcastToRelatedNode *battle_character_tasks[12];

extern s32 battle_characters_on_opposite_sides(u8 kind, BattleEffectBroadcastToRelatedNode *node);
extern void battle_object_prepare_update(BattleEffectBroadcastToRelatedNode *node, void *first, void *second, void *third);

void battle_effect_broadcast_to_related(void *first, void *second, BattleEffectBroadcastToRelatedNode *node, s8 exclude, void *third)
{
    BattleEffectBroadcastToRelatedRecord *record;
    BattleEffectBroadcastToRelatedRecord *other;
    s16 i;
    s32 matched;
    s32 related;

    record = node->payload_24->record_4C;
    for (i = 0; i < 12; i++) {
        if (battle_character_tasks[i] != 0) {
            other = battle_character_tasks[i]->payload_24->record_4C;
            related = battle_characters_on_opposite_sides(other->kind_00, node);
            if (exclude != 0 && related != 0) {
                matched = 0;
            } else if (exclude == 0 && related == 0) {
                matched = 0;
            } else {
                matched = 1;
            }
            if (matched != 0) {
                record->kind_5A = other->kind_00;
                record->flags_EC |= 0x80;
                battle_object_prepare_update(node, first, second, third);
                record->flags_EC &= ~0x80;
            }
        }
    }
}
