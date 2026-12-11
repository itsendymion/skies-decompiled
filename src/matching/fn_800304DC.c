typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleIntroTaskTask BattleIntroTaskTask;

struct BattleIntroTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    s32 *payload_24;
};

typedef struct BattleIntroTaskGlobals {
    u8 pad_00[0x68];
    void *task_68;
    u32 flags_6C;
} BattleIntroTaskGlobals;

typedef struct BattleIntroTaskRecord {
    u32 flags_00;
    u8 pad_04[0x20];
} BattleIntroTaskRecord;

extern BattleIntroTaskGlobals battle_state;
extern s32 battle_intro_event9_frames;
extern s32 battle_mode_state;
extern s32 active_pad_index;
extern s16 battle_setup[];
extern s32 battle_two_pass_state[];
extern BattleIntroTaskRecord lbl_8030A6D4[];
extern const f32 lbl_80348568;
extern void *jumptable_802DBF90[];

extern void battle_resource_load_common_tables(void);
extern void battle_queue_character_models(s32 arg0, BattleIntroTaskTask *task);
extern void battle_register_character_models(s32 arg0, s32 arg1, BattleIntroTaskTask *task);
extern s16 battle_resources_count_pending(s32 *table, s32 arg1);
extern void battle_queue_model_archives(s32 arg0, s32 arg1);
extern void battle_queue_crew_archive(void);
extern s32 battle_resources_ready(void);
extern void fade_start_from_black(f32 value);
extern void capture_release_texture(void);
extern void capture_find_or_setup_texture(s32 value);

void battle_intro_task(BattleIntroTaskTask *task) {
    s32 *payload;
    BattleIntroTaskTask *self = task;

    payload = self->payload_24;

    switch (self->state_19) {
    case 0:
        self->state_19 = 1;
        payload[0] = 0x1E;
        capture_find_or_setup_texture(1);
        battle_intro_event9_frames = 0;
        break;
    case 1:
        if ((battle_state.flags_6C & 0x80000000) != 0) {
            break;
        }
        battle_state.task_68 = 0;
        self->state_19 = 2;
        break;
    case 2:
        if ((battle_state.flags_6C & 0x80000000) != 0) {
            break;
        }
        battle_resource_load_common_tables();
        battle_state.task_68 = 0;
        battle_queue_character_models(2, self);
        self->state_19 = 3;
        break;
    case 3:
        if ((battle_state.flags_6C & 0x80000000) != 0) {
            break;
        }
        fade_start_from_black(lbl_80348568);
        self->state_19 = 4;
        break;
    case 4:
        battle_state.task_68 = 0;
        battle_queue_model_archives(0, 0);
        self->state_19 = 5;
        break;
    case 5:
        if ((battle_state.flags_6C & 0x80000000) != 0) {
            break;
        }
        self->state_19 = 8;
        break;
    case 6:
        if ((battle_state.flags_6C & 0x80000000) != 0) {
            break;
        }
        battle_state.task_68 = 0;
        battle_register_character_models(4, 1, self);
        self->state_19 = 7;
        break;
    case 7:
        if (battle_resources_count_pending(payload + 1, 1) != 0) {
            break;
        }
        battle_resources_count_pending(payload + 1, 1);
        self->state_19 = 0xB;
        break;
    case 8:
        if ((battle_state.flags_6C & 0x80000000) != 0) {
            break;
        }
        battle_state.task_68 = 0;
        battle_register_character_models(3, 0, self);
        self->state_19 = 9;
        break;
    case 9:
        if (battle_resources_count_pending(payload + 1, 1) != 0) {
            break;
        }
        battle_resources_count_pending(payload + 1, 1);
        self->state_19 = 6;
        break;
    case 11:
        self->state_19 = 0xC;
        break;
    case 12:
        self->state_19 = 0xA;
        break;
    case 10:
        battle_state.task_68 = 0;
        battle_queue_crew_archive();
        self->state_19 = 0xD;
        break;
    case 13:
        if ((battle_state.flags_6C & 0x80000000) != 0) {
            break;
        }
        if ((battle_state.flags_6C & 0x00400000) != 0) {
            battle_state.flags_6C &= ~0x00400000U;
            self->state_19 = 0xF;
        } else if ((battle_state.flags_6C & 0x00040000) != 0) {
            battle_state.flags_6C &= ~0x00040000U;
            self->state_19 = 0x10;
        } else {
            self->state_19 = 0x11;
        }
        break;
    case 14:
        break;
    case 15:
        if ((battle_state.flags_6C & 0x00800000) != 0) {
            self->state_19 = 0x11;
        }
        break;
    case 16:
        self->state_19 = 0x11;
        break;
    case 17:
        if ((battle_state.flags_6C & 0x00800000) != 0) {
            payload[0] = 0;
            break;
        }
        if (payload[0] != 0) {
            payload[0]--;
            if ((lbl_8030A6D4[active_pad_index].flags_00 & 0x00000100) == 0) {
                break;
            }
            payload[0] = 0;
            break;
        }
        if (battle_resources_ready() == 0) {
            break;
        }
        if (battle_setup[0] == 9 && battle_intro_event9_frames < 0x5A) {
            battle_intro_event9_frames++;
            break;
        }
        battle_mode_state = 5;
        battle_state.task_68 = 0;
        self->flags_18 |= 0x40;
        capture_release_texture();
        battle_state.flags_6C |= 0x800;
        battle_two_pass_state[0] = 0;
        break;
    default:
        break;
    }

    if ((battle_state.flags_6C & 0x00800000) != 0) {
        payload[0] = 0;
    }
}
