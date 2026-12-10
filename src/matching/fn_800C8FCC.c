typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;

extern unsigned char * route_manager;

extern u32 strlen(const char *text);
extern void *arena_allocate_tracked(u32 size);
extern void fn_8025F120(void *destination, const char *source);
extern void named_file_request(const char *name);

s32 named_route_start_load(const char *name, s8 index)
{
    if ((*(void ***)(route_manager + 0x24))[index] == 0) {
        (*(void ***)(route_manager + 0x24))[index] =
            arena_allocate_tracked(strlen(name));
        fn_8025F120(
            (*(void ***)(route_manager + 0x24))[index],
            name);
        named_file_request(name);
        return index;
    }

    return -1;
}
