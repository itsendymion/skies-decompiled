typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct BattleCommandFadeModelTaskSettings {
    u8 pad_00[0x14];
    s16 start_14;
    u8 pad_16[0x02];
    s16 divisor_18;
    u8 pad_1A[0x02];
    u8 target_1C;
} BattleCommandFadeModelTaskSettings;

typedef struct BattleCommandFadeModelTaskModel {
    void *display_00;
    u8 pad_04[0x40];
    u8 mode_44;
    u8 pad_45[0x07];
    u8 *kind_4C;
} BattleCommandFadeModelTaskModel;

typedef struct BattleCommandFadeModelTaskObject {
    u8 pad_00[0x24];
    BattleCommandFadeModelTaskModel *payload_24;
} BattleCommandFadeModelTaskObject;

typedef struct BattleCommandFadeModelTaskPayload {
    u8 pad_00[0x4C];
    s16 frame_4C;
    u8 alpha_4E;
    u8 pad_4F[0x01];
    BattleCommandFadeModelTaskObject *object_50;
    BattleCommandFadeModelTaskSettings *settings_54;
} BattleCommandFadeModelTaskPayload;

typedef struct BattleCommandFadeModelTaskNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandFadeModelTaskPayload *payload_24;
} BattleCommandFadeModelTaskNode;

typedef struct {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleCommandFadeModelTaskGlobals;

extern BattleCommandFadeModelTaskGlobals battle_state;

extern void battle_ninja_tree_write_material_word_forward(void *display, u32 colour, u32 mask, s32 mode);
extern s32 battle_slot_status_bits(u8 kind, s32 flag);

void battle_command_fade_model_task(BattleCommandFadeModelTaskNode *node)
{
    BattleCommandFadeModelTaskPayload *payload = node->payload_24;
    u8 *kind = payload->object_50->payload_24->kind_4C;
    BattleCommandFadeModelTaskSettings *settings;
    s16 divisor;
    u8 target;
    s32 alpha;
    s32 step;

    switch (node->state_19) {
    case 0:
        settings = payload->settings_54;
        if (payload->frame_4C >= settings->start_14) {
            divisor = settings->divisor_18;
            if (divisor != 0) {
                target = settings->target_1C;
                alpha = payload->alpha_4E;
                step = target / divisor;
                if ((u16)(alpha + (u16)step) >= target) {
                    payload->alpha_4E = target;
                    node->state_19 = 1;
                } else {
                    payload->alpha_4E = alpha + (u8)step;
                }
                if (payload->alpha_4E >= payload->settings_54->target_1C) {
                    node->state_19 = 1;
                }
            } else {
                node->state_19 = 1;
                payload->alpha_4E = payload->settings_54->target_1C;
            }
        }
        if (payload->alpha_4E > 0xFE) {
            payload->alpha_4E = 0xFE;
        }
        battle_ninja_tree_write_material_word_forward(payload->object_50->payload_24->display_00, payload->alpha_4E | 0xFFFFFF00, 0xFFFFFFFF, 0);
        payload->object_50->payload_24->mode_44 = 4;
        break;
    case 1:
        if (battle_slot_status_bits(*kind, 0x10) == 0) {
            battle_ninja_tree_write_material_word_forward(payload->object_50->payload_24->display_00, 0xFFFFFF00, 0xFFFFFFFF, 0);
            payload->object_50->payload_24->mode_44 = 0;
            node->state_19 = 3;
        }
        break;
    case 2:
        if (payload->alpha_4E > 10) {
            payload->alpha_4E -= 10;
        } else {
            payload->alpha_4E = 0;
        }
        if (payload->alpha_4E == 0) {
            payload->alpha_4E = 0;
            payload->object_50->payload_24->mode_44 = 0;
            node->state_19 = 3;
        }
        battle_ninja_tree_write_material_word_forward(payload->object_50->payload_24->display_00, payload->alpha_4E | 0xFFFFFF00, 0xFFFFFFFF, 0);
        break;
    case 3:
        node->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->frame_4C++;
}
