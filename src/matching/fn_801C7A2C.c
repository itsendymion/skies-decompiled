typedef signed int s32;
typedef float f32;

typedef struct BoxCornersSortTwinRecord {
    f32 x;
    f32 y;
    f32 z;
} BoxCornersSortTwinRecord;

#define SWAP_WITH_TEMP(temp, left, right) \
    do { \
        (temp) = *(left); \
        *(left) = *(right); \
        *(right) = (temp); \
    } while (0)

void box_corners_sort_twin(BoxCornersSortTwinRecord *records)
{
    BoxCornersSortTwinRecord temp[7];
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        for (j = i + 1; j < 8; j++) {
            if (records[i].y < records[j].y) {
                SWAP_WITH_TEMP(temp[6], &records[j], &records[i]);
            }
        }
    }

    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            if (records[i].x > records[j].x) {
                SWAP_WITH_TEMP(temp[0], &records[j], &records[i]);
            }
        }
    }

    for (i = 4; i < 7; i++) {
        for (j = i + 1; j < 8; j++) {
            if (records[i].x > records[j].x) {
                SWAP_WITH_TEMP(temp[1], &records[j], &records[i]);
            }
        }
    }

    if (records[0].z < records[1].z) {
        SWAP_WITH_TEMP(temp[2], &records[1], &records[0]);
    }
    if (records[2].z > records[3].z) {
        SWAP_WITH_TEMP(temp[3], &records[3], &records[2]);
    }
    if (records[4].z < records[5].z) {
        SWAP_WITH_TEMP(temp[4], &records[5], &records[4]);
    }
    if (records[6].z > records[7].z) {
        SWAP_WITH_TEMP(temp[5], &records[7], &records[6]);
    }
}
