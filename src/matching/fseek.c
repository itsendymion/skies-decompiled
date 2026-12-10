typedef struct _FILE FILE;

extern int fn_8025C2D4(FILE *stream, long offset, int origin);

int fseek(FILE *stream, long offset, int origin) {
    return fn_8025C2D4(stream, offset, origin);
}
