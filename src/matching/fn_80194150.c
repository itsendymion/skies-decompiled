typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SettingsApplyRumbleGlobals {
    char pad_00[0x8B4];
    s32 busy_8B4;
} SettingsApplyRumbleGlobals;

typedef struct SettingsApplyRumbleProbe {
    char pad_00[0x08];
    s32 ready_08;
} SettingsApplyRumbleProbe;

extern SettingsApplyRumbleGlobals menu_page_records;
extern SettingsApplyRumbleProbe rumble_option_probe;
extern u32 event_flag_bits[];
extern s32 rumble_sample_frames;
extern s32 rumble_sample_pad;
extern u8 rumble_sample_packet[5];

extern void rumble_stop_and_clear(s32 handle);

static inline s32 flag_get(u32 n)
{
    return (event_flag_bits[n >> 5] >> (n & 0x1F)) & 1;
}

static inline void flag_set(u32 n)
{
    event_flag_bits[n >> 5] |= 1U << (n & 0x1F);
}

static inline void flag_clear(u32 n)
{
    event_flag_bits[n >> 5] &= ~(1U << (n & 0x1F));
}

void settings_apply_rumble(void)
{
    if (menu_page_records.busy_8B4 == 0) {
        if (flag_get(0x444) == 0) {
            flag_set(0x444);
            if (rumble_option_probe.ready_08 != 0) {
                rumble_sample_pad = 0;
            }
            if (rumble_sample_frames != 0) {
                rumble_stop_and_clear(rumble_sample_pad);
            }
            rumble_sample_frames = 0xF;
            rumble_sample_packet[0] = 1;
            rumble_sample_packet[1] = 1;
            rumble_sample_packet[2] = 7;
            rumble_sample_packet[3] = 0xF;
            rumble_sample_packet[4] = 0;
        }
    } else {
        flag_clear(0x444);
    }
}
