typedef signed char s8;
typedef unsigned int u32;

typedef int (*Fn8017A6A4Callback)(void);

typedef struct SettingsScreenRefreshOptionsOwner {
    unsigned char pad_00[0x24];
    void **slot_24;
} SettingsScreenRefreshOptionsOwner;

typedef struct SettingsScreenRefreshOptionsState {
    u32 flags_00;
    u32 pad_04[2];
    u32 flags_0C;
    unsigned char pad_10[0x3C];
    u32 field_4C;
} SettingsScreenRefreshOptionsState;

extern Fn8017A6A4Callback settings_option_available[3];
extern SettingsScreenRefreshOptionsOwner *field_menu_root;
extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                        s8 arg5);
extern void field_menu_set_help_text(void *value);

void settings_screen_refresh_options(void)
{
    int i;
    int index;
    u32 mask;
    SettingsScreenRefreshOptionsState *state;
    u32 bit;

    state = field_menu_root->slot_24[0];
    mask = 0;
    index = -1;
    i = 0;
    bit = 1;
    do {
        if (settings_option_available[i]()) {
            mask |= bit << i;
            if (index != -1) {
                index = i;
            }
        }
        i++;
    } while (i < 3);
    state->flags_0C = mask;
    state->field_4C = 0;
    menu_record_set_five_flags(&state->flags_00, 1, 0, 0, 0, 1);
    field_menu_set_help_text(0);
}
