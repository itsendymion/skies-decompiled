typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80008C68Actor {
    u8 player_id;
    u8 pad_01[0xeb];
    u32 flags_ec;
    u8 pad_f0[0x74];
    f32 speed_164;
} Fn80008C68Actor;

typedef struct Fn80008C68State {
    u8 pad_00[0x4c];
    Fn80008C68Actor *actor;
} Fn80008C68State;

typedef struct Fn80008C68Obj {
    u8 pad_00[0x24];
    Fn80008C68State *state;
} Fn80008C68Obj;

extern void *lbl_80347394;
extern s32 current_battle_phase;
__declspec(section ".sdata2") extern const f32 lbl_80348070;

extern s8 battle_actor_classify_state_record(Fn80008C68Actor *actor);
extern s32 battle_slot_status_bits(u8 player_id, s32 mask);

s32 battle_command_is_offered(s32 action, Fn80008C68Obj *obj) {
    Fn80008C68Actor *actor = obj->state->actor;

    if ((s8)actor->player_id >= 12) {
        return 1;
    }
    if (battle_actor_classify_state_record(actor) == 2) {
        switch (action) {
        case 0x3000e:
            return 0;
        }
    }
    if ((actor->flags_ec & 8) != 0) {
        switch (action) {
        case 0x30055:
            return 0;
        }
    }
    if ((actor->flags_ec & 0x100000) != 0) {
        switch (action) {
        case 0x30036:
            return actor->speed_164 > lbl_80348070;
        case 0x30004:
            return 1;
        case 0x3000e:
            if (lbl_80347394 != 0) {
                return 1;
            }
            if (battle_slot_status_bits(actor->player_id, 0x800) != 0) {
                return 0;
            }
            break;
        }
        return 0;
    }
    if (battle_slot_status_bits(actor->player_id, 0x800) != 0 && current_battle_phase != 7) {
        switch (action) {
        case 0x3000e:
            return 0;
        }
    }
    return 1;
}
