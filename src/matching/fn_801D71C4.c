typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ControllerStopMotorAndResetController {
    unsigned char data[0xA];
    s8 error;
} ControllerStopMotorAndResetController;

extern ControllerStopMotorAndResetController *pad_status_current;

extern void fn_80240BF8(s32 channel, u32 command);
extern s32 fn_80240530(u32 mask);
extern void fn_8024084C(ControllerStopMotorAndResetController *controller);

void controller_stop_motor_and_reset(void) {
    s32 status;

    fn_80240BF8(0, 2);
    do {
        status = fn_80240530(0x80000000);
        if (status == 0) {
            fn_8024084C(pad_status_current);
            if (pad_status_current->error == -1) {
                status = 1;
            }
        }
    } while (status == 0);
}
