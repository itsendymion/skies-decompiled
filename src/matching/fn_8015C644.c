typedef signed char s8;
typedef unsigned int u32;

typedef struct ShipRouteFileLoadFormatState {
    unsigned char pad_00[4];
    u32 value_04;
    s8 value_08;
} ShipRouteFileLoadFormatState;

extern ShipRouteFileLoadFormatState party_route;
extern char ship_route_file_format[];
extern u32 field_directory;
extern int fn_8025CB24(char *destination, const char *format, ...);
extern int file_exists_on_disc(const char *text);
extern void *file_load_whole(const char *text);
extern void *ship_ai_rules;

void ship_route_file_load(void) {
    char text[0x20];

    fn_8025CB24(text, ship_route_file_format, field_directory,
                party_route.value_04, party_route.value_08);
    if (file_exists_on_disc(text) == 1) {
        ship_ai_rules = file_load_whole(text);
    }
}
