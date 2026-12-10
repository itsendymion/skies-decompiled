typedef signed char s8;

typedef struct Fn8003FA70Inner {
    s8 entry_state;
    char inner_01[0x05];
    signed short state_06;
} Fn8003FA70Inner;

typedef struct Fn8003FA70Payload {
    char payload_00[0x4C];
    Fn8003FA70Inner *inner;
} Fn8003FA70Payload;

typedef struct Fn8003FA70Object {
    char object_00[0x24];
    Fn8003FA70Payload *payload;
} Fn8003FA70Object;

typedef struct Fn8003FA70Slot {
    void *resource;
    s8 state;
    char reserved_05[0x0B];
} Fn8003FA70Slot;

typedef struct Fn8003FA70Global {
    char global_00[0x72];
    s8 state;
    char global_73[0x09];
    void *resource_7C;
    void *resource_80;
    char global_84[0x48];
    Fn8003FA70Slot slots[2];
} Fn8003FA70Global;

extern Fn8003FA70Global battle_state;
extern int audio_stream_always_ready(void *resource);

int battle_voice_is_ready(Fn8003FA70Object *object) {
    Fn8003FA70Inner *inner = object->payload->inner;
    Fn8003FA70Global *global = &battle_state;
    s8 index;
    s8 matches = 0;

    if (global->state == inner->entry_state) {
        if (global->resource_7C != 0 && global->resource_80 != 0) {
            global->state = -1;
            return 1;
        }
        return 0;
    }

    for (index = 0; index < 2; index++) {
        if (inner->entry_state == global->slots[index].state &&
            global->slots[index].resource != 0) {
            if (audio_stream_always_ready(global->slots[index].resource) == 0) {
                return 0;
            }
            matches++;
        }
    }

    if (matches != 0) {
        return 1;
    }
    return -1;
}
