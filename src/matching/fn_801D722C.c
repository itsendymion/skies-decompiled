typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ControllerClearStatePadStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
    u8 pad_0B;
} ControllerClearStatePadStatus;

extern ControllerClearStatePadStatus *pad_status_current;
extern ControllerClearStatePadStatus *pad_status_previous;

extern void fn_80240634(void);
extern u32 fn_8024084C(ControllerClearStatePadStatus *status);
extern void memset(void *destination, s32 value, u32 size);
extern void memcpy(void *destination, const void *source, u32 size);

/* The controller module's private state, held together in one section base by
 * retail (translation-unit-local objects). The split exports them as global
 * symbols for the neighbouring controller functions. */
static u8 rumble_state[0x1C];
static u8 pad_records[0x70];
static ControllerClearStatePadStatus lbl_80311CBC[2][4];

/* Matching-only emission-order aid: the retail unit places the controller
 * state before the repeat table because earlier functions of the unit touch
 * it first; the selector drops this helper's text. */
u8 *fn_801D722C_state(void)
{
    return rumble_state;
}

void controller_clear_state(void)
{
    fn_80240634();
    memset(pad_records, 0, sizeof(pad_records));
    pad_status_current = lbl_80311CBC[0];
    pad_status_previous = lbl_80311CBC[1];
    fn_8024084C(lbl_80311CBC[0]);
    memcpy(pad_status_previous, pad_status_current, sizeof(lbl_80311CBC[0]));
    memset(rumble_state, 0, sizeof(rumble_state));
}
