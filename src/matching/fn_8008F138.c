typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;

typedef struct BattleCommandStartPieceKnockOffNested {
    u8 pad_000[0x154];
    s32 value_154;
} BattleCommandStartPieceKnockOffNested;

typedef struct BattleCommandStartPieceKnockOffResource {
    u8 pad_00[0x08];
    s32 value_08;
    u8 pad_0C[0x28];
    float vector_34[3];
    u8 pad_40[0x04];
    u8 flag_44;
    u8 pad_45[0x07];
    BattleCommandStartPieceKnockOffNested* nested_4C;
} BattleCommandStartPieceKnockOffResource;

typedef struct BattleCommandStartPieceKnockOffDescriptor {
    u8 pad_00[0x24];
    BattleCommandStartPieceKnockOffResource* resource_24;
} BattleCommandStartPieceKnockOffDescriptor;

typedef struct BattleCommandStartPieceKnockOffOwnerValue {
    u8 pad_00[0x10];
    s16 value_10;
} BattleCommandStartPieceKnockOffOwnerValue;

typedef struct BattleCommandStartPieceKnockOffOwner {
    u8 pad_00[0x0C];
    BattleCommandStartPieceKnockOffOwnerValue* value_0C;
} BattleCommandStartPieceKnockOffOwner;

typedef struct BattleCommandStartPieceKnockOffPayload {
    BattleCommandStartPieceKnockOffDescriptor* descriptor_00;
    void* owner_value_04;
    s32 nested_value_08;
    u8 pad_0C[0x04];
    s32 resource_value_10;
    u8 pad_14[0x28];
    float vector_3C[3];
    u8 pad_48[0x04];
    u8 flag_4C;
} BattleCommandStartPieceKnockOffPayload;

typedef struct BattleCommandStartPieceKnockOffWrapper {
    u8 pad_00[0x24];
    BattleCommandStartPieceKnockOffPayload* payload_24;
} BattleCommandStartPieceKnockOffWrapper;

extern s32 battle_command_params_apply_to_actor(void* owner_value, BattleCommandStartPieceKnockOffNested* nested);
extern BattleCommandStartPieceKnockOffWrapper* battle_task_node_create_counted(void (*callback)(void));
extern void arena_allocate_filled(BattleCommandStartPieceKnockOffPayload** payload, s32 size, s32 mode);
extern s32 ninja_tree_nth_node_preorder(s32 nested_value, unsigned short owner_value);
extern void battle_piece_knock_off_task(void);

s32 battle_command_start_piece_knock_off(BattleCommandStartPieceKnockOffOwner* owner,
                 BattleCommandStartPieceKnockOffDescriptor* descriptor) {
    BattleCommandStartPieceKnockOffResource* resource = descriptor->resource_24;
    BattleCommandStartPieceKnockOffNested* nested = resource->nested_4C;
    BattleCommandStartPieceKnockOffOwnerValue* owner_value = owner->value_0C;
    BattleCommandStartPieceKnockOffWrapper* wrapper;
    BattleCommandStartPieceKnockOffPayload* payload;

    if (battle_command_params_apply_to_actor(owner_value, nested) != 0) {
        wrapper = battle_task_node_create_counted(battle_piece_knock_off_task);
        arena_allocate_filled(&wrapper->payload_24, 0x114, 0);
        payload = wrapper->payload_24;
        payload->descriptor_00 = descriptor;
        payload->owner_value_04 = owner_value;
        payload->nested_value_08 = ninja_tree_nth_node_preorder(nested->value_154,
                                               owner_value->value_10);
        payload->resource_value_10 = resource->value_08;
        payload->vector_3C[0] = resource->vector_34[0];
        payload->vector_3C[1] = resource->vector_34[1];
        payload->vector_3C[2] = resource->vector_34[2];
        payload->flag_4C = resource->flag_44;
    } else {
        return 0;
    }
    return 1;
}
