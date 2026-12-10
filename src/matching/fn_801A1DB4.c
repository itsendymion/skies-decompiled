typedef unsigned char u8;
typedef unsigned short u16;

typedef struct DateStamp {
    u16 year;
    u8 month, day, hours, minutes, seconds, day_of_week, reserved;
} DateStamp;

/* One save-file entry of the file list (0x2C bytes). */
typedef struct SaveEntry {
    u8 pad_00[0x10];
    int kind;
    u8 pad_14[0x0E];
    u16 year;
    u8 month;
    u8 day;
    u8 hours;
    u8 minutes;
    u8 seconds;
    u8 day_of_week;
} SaveEntry;

typedef struct SaveList {
    u8 pad_00[5];
    u8 scroll;
    u8 cursor;
    u8 selected;
    u8 pad_08[8];
    SaveEntry entries[7];
} SaveList;

typedef struct Task {
    u8 pad_00[0x24];
    SaveList *list;
} Task;

extern int date_stamp_compare(DateStamp *, DateStamp *);

void card_menu_file_list_entry(Task *task) {
    DateStamp latest;
    DateStamp candidate;
    int i;
    int selected = 0;

    task->list->cursor = 0;
    task->list->scroll = 0;
    task->list->selected = 0;
    latest.year = 0;
    latest.month = latest.day = latest.hours = latest.minutes = latest.seconds = latest.day_of_week =
        latest.reserved = 0;
    for (i = 0; i < 7; i++) {
        /* entries[i] addressed from the list base: kind at +0x20, stamp at +0x32 */
        u8 *record = (u8 *)task->list + i * sizeof(SaveEntry);
        if (*(int *)(record + 0x20) == 1) {
            candidate.year = *(u16 *)(record + 0x32);
            candidate.month = record[0x34];
            candidate.day = record[0x35];
            candidate.hours = record[0x36];
            candidate.minutes = record[0x37];
            candidate.seconds = record[0x38];
            candidate.day_of_week = record[0x39];
            candidate.reserved = 0;
            if (date_stamp_compare(&candidate, &latest) >= 0) {
                latest = candidate;
                selected = i;
            }
        }
    }
    /* Five entries are visible: the cursor stops at the last row and the list scrolls. */
    switch (selected) {
    case 0:
    default:
        task->list->cursor = 0;
        task->list->scroll = 0;
        break;
    case 1:
        task->list->cursor = 1;
        task->list->scroll = 0;
        break;
    case 2:
        task->list->cursor = 2;
        task->list->scroll = 0;
        break;
    case 3:
        task->list->cursor = 3;
        task->list->scroll = 0;
        break;
    case 4:
        task->list->cursor = 4;
        task->list->scroll = 0;
        break;
    case 5:
        task->list->cursor = 4;
        task->list->scroll = 1;
        break;
    case 6:
        task->list->cursor = 4;
        task->list->scroll = 2;
        break;
    }
    task->list->selected = task->list->cursor + task->list->scroll;
}
