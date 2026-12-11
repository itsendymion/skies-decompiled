typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleCommandFpFadeTaskAction {
    char pad_00[0x10];
    s16 mode;
    s16 timer_limit;
    s16 duration;
} BattleCommandFpFadeTaskAction;

typedef struct BattleCommandFpFadeTaskWork {
    char pad_00[4];
    BattleCommandFpFadeTaskAction *action;
    f32 step;
    s16 timer;
} BattleCommandFpFadeTaskWork;

typedef struct BattleCommandFpFadeTaskArg {
    char pad_00[0x18];
    u8 flags;
    u8 state;
    char pad_1A[0xA];
    BattleCommandFpFadeTaskWork *work;
} BattleCommandFpFadeTaskArg;

typedef struct BattleCommandFpFadeTaskGlobalState {
    char pad_00[0x6C];
    f32 field_6C;
    char pad_70[0x22];
    s16 index;
} BattleCommandFpFadeTaskGlobalState;

typedef struct BattleCommandFpFadeTaskObjectFlags {
    char pad_00[0xF0];
    u32 flags;
} BattleCommandFpFadeTaskObjectFlags;

typedef struct BattleCommandFpFadeTaskObjectInner {
    char pad_00[0x4C];
    BattleCommandFpFadeTaskObjectFlags *flags;
} BattleCommandFpFadeTaskObjectInner;

typedef struct BattleCommandFpFadeTaskObject {
    char pad_00[0x24];
    BattleCommandFpFadeTaskObjectInner *inner;
} BattleCommandFpFadeTaskObject;

typedef struct BattleCommandFpFadeTaskGlobals {
    char pad_000[0x1C4];
    int active_count;
    char pad_1C8[4];
    u32 input_flags;
} BattleCommandFpFadeTaskGlobals;

extern BattleCommandFpFadeTaskGlobalState *battle_cut_record;
extern BattleCommandFpFadeTaskGlobals battle_state;
extern const f32 lbl_803488E8;
extern const f32 lbl_803488EC;
extern const f32 lbl_803488F0;

extern BattleCommandFpFadeTaskObject *battle_character_find_by_id_or_first(s8 index);

void battle_command_fp_fade_task(BattleCommandFpFadeTaskArg *arg0) {
    BattleCommandFpFadeTaskWork *work;
    BattleCommandFpFadeTaskObjectFlags *flags;

    if (battle_cut_record == 0) {
        arg0->state = 0xFA;
    } else {
        work = arg0->work;
        flags = battle_character_find_by_id_or_first((s8)battle_cut_record->index)->inner->flags;
    }

    switch (arg0->state) {
        case 0:
            switch (work->action->mode) {
            case 0:
                flags->flags |= 0x80000000;
                break;
            default:
                goto after_high_flag;
            }
after_high_flag:

            if (work->action->duration > 0) {
                work->step = lbl_803488E8 / (f32)work->action->duration;
            } else {
                work->step = lbl_803488E8;
            }

            if (work->action->timer_limit != 0) {
                work->timer = 0;
                arg0->state = 1;
            } else {
                work->timer = 0;
                arg0->state = 3;
            }
            break;

        case 1:
            if ((battle_state.input_flags & 0x80) && !(battle_state.input_flags & 0x10)) {
                if (work->action->timer_limit > work->timer + 30) {
                    work->timer = 30;
                    arg0->state = 2;
                }
            }

            if (work->timer >= work->action->timer_limit - 1) {
                work->timer = 0;
                arg0->state = 3;
            }
            work->timer++;
            break;

        case 2:
            work->timer--;
            if (work->timer == 0) {
                arg0->state = 3;
            }
            break;

        case 3:
            if (work->action->mode == 0) {
                f32 step = work->step;
                f32 current = battle_cut_record->field_6C;
                f32 limit = -1.0f;
                f32 value = current - step;
                battle_cut_record->field_6C = value;
                if (battle_cut_record->field_6C <= limit) {
                    battle_cut_record->field_6C = limit;
                }
            } else {
                f32 step = work->step;
                f32 current = battle_cut_record->field_6C;
                f32 limit = 0.0f;
                f32 value = current + step;
                battle_cut_record->field_6C = value;
                if (battle_cut_record->field_6C >= limit) {
                    battle_cut_record->field_6C = limit;
                }
            }

            if (work->timer >= work->action->duration) {
                arg0->state = 4;
            }
            work->timer++;
            break;

        case 4:
            if (work->action->mode == 1) {
                flags->flags = flags->flags << 1 >> 1;
            }
            arg0->state = 0xFA;
            /* fallthrough */
        case 0xFA:
            arg0->flags |= 0x40;
            battle_state.active_count--;
            break;
    }
}
