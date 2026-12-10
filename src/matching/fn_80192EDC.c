typedef unsigned int u32;

typedef struct GridEntry {
    u32 field_00;
    u32 bitmap_index_04;
    u32 field_08;
} GridEntry;

typedef struct GridSearch {
    int row_00;
    int column_04;
    int direction_08;
    int mode_0C;
    int result_index_10;
    int found_14;
} GridSearch;

extern GridEntry panel_labels[];
extern u32 event_flag_bits[];

static inline unsigned char bitmap_is_set(u32 bit)
{
    return (event_flag_bits[bit >> 5] & (1U << (bit & 31))) != 0;
}

void field_menu_list_step_to_found(GridSearch *search)
{
    int width = 8;
    int row = search->row_00;
    int column = search->column_04;
    int count;

    if (search->mode_0C == 0) {
        width = 6;
    }
    count = 88;
    if (search->mode_0C == 0) {
        count = 24;
    }

    search->found_14 = 0;
    if (search->direction_08 == -1) {
        int index;
        int current = row * width + column;
        index = current - 1;
        for (; index >= 0; index--) {
            u32 bitmap_index = panel_labels[index].bitmap_index_04;
            u32 bit_flags = bitmap_is_set(bitmap_index);
            if ((bit_flags & 1U) != 0) {
                search->found_14 = 1;
                search->result_index_10 = index;
                break;
            }
        }
        if (search->found_14 != 1) {
            for (index = count - 1; index > current; index--) {
                u32 bitmap_index = panel_labels[index].bitmap_index_04;
                int mask = event_flag_bits[bitmap_index >> 5] &
                           (1 << (bitmap_index & 0x1F));
                if (((u32)(-mask | mask) >> 31) != 0) {
                    search->found_14 = 1;
                    search->result_index_10 = index;
                    break;
                }
            }
        }
    } else {
        int current = row * width + column;
        int index;
        index = current + 1;
        for (; index < count; index++) {
            u32 bitmap_index = panel_labels[index].bitmap_index_04;
            int mask = event_flag_bits[bitmap_index >> 5] &
                       (1 << (bitmap_index & 0x1F));
            if (((u32)(-mask | mask) >> 31) != 0) {
                search->found_14 = 1;
                search->result_index_10 = index;
                break;
            }
        }
        if (search->found_14 != 1) {
            for (index = 0; index < current; index++) {
                u32 bitmap_index = panel_labels[index].bitmap_index_04;
                u32 bit_flags = bitmap_is_set(bitmap_index);
                if ((bit_flags & 1U) != 0) {
                    search->found_14 = 1;
                    search->result_index_10 = index;
                    break;
                }
            }
        }
    }

    if (search->found_14 == 1) {
        search->row_00 = search->result_index_10 / width;
        search->column_04 = search->result_index_10 % width;
    }
}
