#include "battle/boot/transition_loop.h"

/*
 * Maps DVDGetDriveStatus to a disc-error message index (0..4), or -1
 * when there is no error to show. No disc, cover open and wrong disc
 * also set the disc-error latch.
 */
s32 disc_error_message_for_status(void) {
    s32 status = DVDGetDriveStatus() + 1;

    switch (status) {
    /* DVD_STATE_FATAL_ERROR (-1) */
    case 0:
        return 0;
    /* DVD_STATE_NO_DISK */
    case 5:
        disc_error_latch = 1;
        return 1;
    /* DVD_STATE_COVER_OPEN */
    case 6:
        disc_error_latch = 1;
        return 2;
    /* DVD_STATE_WRONG_DISK */
    case 7:
        disc_error_latch = 1;
        return 3;
    /* DVD_STATE_RETRY */
    case 12:
        return 4;
    }

    return -1;
}
