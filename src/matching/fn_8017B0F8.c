typedef signed char s8;
typedef unsigned int u32;

typedef int (*Fn8017B0F8Callback)(void);

typedef struct RoutePageRefreshOptionsOwner {
    unsigned char pad_00[0x24];
    void **slot_24;
} RoutePageRefreshOptionsOwner;

typedef struct RoutePageRefreshOptionsState {
    u32 flags_00;
    u32 pad_04[2];
    u32 flags_0C;
    unsigned char pad_10[0x3C];
    u32 field_4C;
} RoutePageRefreshOptionsState;

extern Fn8017B0F8Callback route_page_option_available[2];
extern RoutePageRefreshOptionsOwner *field_menu_root;
extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                        s8 arg5);

void route_page_refresh_options(void)
{
    int i;
    int index;
    u32 mask;
    RoutePageRefreshOptionsState *state;
    u32 bit;

    state = field_menu_root->slot_24[0];
    mask = 0;
    index = -1;
    i = 0;
    bit = 1;
    do {
        if (route_page_option_available[i]()) {
            mask |= bit << i;
            if (index != -1) {
                index = i;
            }
        }
        i++;
    } while (i < 2);
    state->flags_0C = mask;
    state->field_4C = 0;
    menu_record_set_five_flags(&state->flags_00, 1, 0, 0, 0, 1);
}
