typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80061FCCAction {
    char pad_00[0x10];
    s16 mode;
    s16 timer_limit;
    s16 duration;
} Fn80061FCCAction;

typedef struct Fn80061FCCWork {
    char pad_00[4];
    Fn80061FCCAction *action;
    f32 step;
    s16 timer;
} Fn80061FCCWork;

typedef struct Fn80061FCCArg {
    char pad_00[0x18];
    u8 flags;
    u8 state;
    char pad_1A[0xA];
    Fn80061FCCWork *work;
} Fn80061FCCArg;

typedef struct Fn80061FCCGlobalState {
    char pad_00[0x6C];
    f32 field_6C;
    char pad_70[0x22];
    s16 index;
} Fn80061FCCGlobalState;

typedef struct Fn80061FCCObjectFlags {
    char pad_00[0xF0];
    u32 flags;
} Fn80061FCCObjectFlags;

typedef struct Fn80061FCCObjectInner {
    char pad_00[0x4C];
    Fn80061FCCObjectFlags *flags;
} Fn80061FCCObjectInner;

typedef struct Fn80061FCCObject {
    char pad_00[0x24];
    Fn80061FCCObjectInner *inner;
} Fn80061FCCObject;

typedef struct Fn80061FCCGlobals {
    char pad_000[0x1C4];
    int active_count;
    char pad_1C8[4];
    u32 input_flags;
} Fn80061FCCGlobals;

extern Fn80061FCCGlobalState *battle_cut_record;
extern Fn80061FCCGlobals battle_state;
extern const f32 lbl_803488E8;
extern const f32 lbl_803488EC;
extern const f32 lbl_803488F0;

extern Fn80061FCCObject *battle_character_find_by_id_or_first(s8 index);

void battle_command_fp_fade_task(Fn80061FCCArg *arg0) {
    Fn80061FCCWork *work;
    Fn80061FCCObjectFlags *flags;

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
