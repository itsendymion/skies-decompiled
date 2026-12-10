typedef signed int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct AvailabilityQuery {
    u8 *state;
    s32 enabled;
} AvailabilityQuery;

extern u8 *ship_party_record(void);

s32 ship_option_page_collect(s8 *output, s32 page)
{
    s32 remaining;
    s32 index;
    s32 count;
    s32 valid;
    s32 result = 0;

    if (output != 0) {
        remaining = page * 6;
        index = 0;
        while (index < 0x16 && remaining > 0) {
            AvailabilityQuery query;

            query.enabled = 0;
            query.state = ship_party_record() + 0x238;
            if (query.state != 0) {
                valid = 0;
                if (index >= 0 && index < 0x16) {
                    valid = 1;
                }
                if (valid != 0) {
                    query.enabled =
                        ((*(u32 *)(query.state + 0x58) & (1 << index)) != 0);
                }
            }
            if (query.enabled != 0) {
                remaining--;
            }
            index++;
        }

        count = 0;
        while (index < 0x16 && count < 6) {
            AvailabilityQuery query;

            query.enabled = 0;
            query.state = ship_party_record() + 0x238;
            if (query.state != 0) {
                valid = 0;
                if (index >= 0 && index < 0x16) {
                    valid = 1;
                }
                if (valid != 0) {
                    query.enabled =
                        ((*(u32 *)(query.state + 0x58) & (1 << index)) != 0);
                }
            }
            if (query.enabled != 0) {
                output[count] = index;
                count++;
            }
            index++;
        }

        result = count;
        while (count < 6) {
            output[count] = -1;
            count++;
        }
    }

    return result;
}
