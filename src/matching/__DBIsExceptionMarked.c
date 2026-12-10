extern unsigned int *__DBInterface;

unsigned int __DBIsExceptionMarked(unsigned char exception) {
    return __DBInterface[1] & (1U << exception);
}
