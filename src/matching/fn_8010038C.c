typedef signed int s32;
typedef unsigned int u32;

typedef struct RouteWarpParserRuntime {
    s32 pad_00;
    void *block_04;
    void* pending_08;
} RouteWarpParserRuntime;

extern RouteWarpParserRuntime* field_data_find_node(char *path);
extern void field_data_take_result(void* pending);

s32 named_file_take_if_loaded(char *path) {
    RouteWarpParserRuntime* parser;

    parser = field_data_find_node(path);
    if (parser == 0) {
        return 0;
    }

    if (parser->block_04 == 0) {
        return 0;
    }

    if (parser->pending_08 != 0) {
        field_data_take_result(parser->pending_08);
        parser->pending_08 = 0;
    }

    return 1;
}
