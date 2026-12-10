typedef unsigned char u8;
typedef signed int s32;
typedef struct Entry { s32 value_0; void *payload_4; } Entry;
typedef struct Globals { u8 pad_0[0x14]; Entry *entries_14; } Globals;
extern Globals field_script_state;

s32 script_call_queue_deferred(s32 value, void *payload)
{
    s32 index;
    for (index = 0; index < 0x180; index++) {
        if (field_script_state.entries_14[index].payload_4 == 0) {
            field_script_state.entries_14[index].value_0 = value;
            field_script_state.entries_14[index].payload_4 = payload;
            return 1;
        }
    }
    return 0;
}
