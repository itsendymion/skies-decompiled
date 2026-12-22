typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef float f32;

typedef struct BattleCommandAllFadeOutTaskResource {
    u8 pad_00[0x14];
    s16 threshold_14;
    s16 threshold_16;
} BattleCommandAllFadeOutTaskResource;

typedef struct BattleCommandAllFadeOutTaskPayload {
    u8 pad_00[0x04];
    s16 count_04;
    u8 pad_06[0x02];
    BattleCommandAllFadeOutTaskResource *resource_08;
} BattleCommandAllFadeOutTaskPayload;

typedef struct BattleCommandAllFadeOutTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandAllFadeOutTaskPayload *payload_24;
} BattleCommandAllFadeOutTaskTask;

typedef struct BattleCommandAllFadeOutTaskGlobals {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
} BattleCommandAllFadeOutTaskGlobals;

extern BattleCommandAllFadeOutTaskGlobals battle_state;
extern void *battle_debug_root;
extern s32 screen_fading;
extern f32 fade_level;
extern f32 lbl_80348868;
extern f32 lbl_8034886C;
extern f32 lbl_80348870;

extern void fade_restart_with_idle_dimmer(void);
extern void fade_start_to_black(f32 value);
extern void fade_start_from_black(f32 value);
extern void fade_request_step_flag(void);

void battle_command_all_fade_out_task(BattleCommandAllFadeOutTaskTask *task) {
    BattleCommandAllFadeOutTaskPayload *payload = task->payload_24;

    switch (task->state_19) {
    case 0:
        if (payload->count_04 >= payload->resource_08->threshold_14) {
            fade_restart_with_idle_dimmer();
            fade_start_to_black(lbl_80348868);
            screen_fading = 1;
            fade_level = lbl_8034886C;
            if (battle_debug_root == 0) {
                task->state_19 = 0xFA;
            } else {
                task->state_19 = 2;
            }
        }
        break;
    case 1:
        break;
    case 2:
        if (payload->count_04 >= payload->resource_08->threshold_16) {
            fade_start_from_black(lbl_80348870);
            screen_fading = 1;
            fade_level = lbl_8034886C;
            task->state_19 = 0xFA;
        }
        break;
    case 3:
        if (screen_fading == 0) {
            fade_request_step_flag();
            task->state_19 = 0xFA;
        }
        break;
    case 0xFA:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->count_04++;
}
