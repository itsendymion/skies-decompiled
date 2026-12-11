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
extern SettingsApplyRumbleProbe lbl_80307628;
extern u32 event_flag_bits[];
extern s32 lbl_8034713C;
extern s32 lbl_80347140;
extern u8 lbl_80347134[5];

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
            if (lbl_80307628.ready_08 != 0) {
                lbl_80347140 = 0;
            }
            if (lbl_8034713C != 0) {
                rumble_stop_and_clear(lbl_80347140);
            }
            lbl_8034713C = 0xF;
            lbl_80347134[0] = 1;
            lbl_80347134[1] = 1;
            lbl_80347134[2] = 7;
            lbl_80347134[3] = 0xF;
            lbl_80347134[4] = 0;
        }
    } else {
        flag_clear(0x444);
    }
}
