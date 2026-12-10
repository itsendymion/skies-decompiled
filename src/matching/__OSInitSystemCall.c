typedef unsigned int u32;

extern unsigned char __OSSystemCallVectorStart[];
extern unsigned char __OSSystemCallVectorEnd[];

extern void *memcpy(void *dest, const void *src, u32 size);
extern void DCFlushRangeNoSync(void *address, u32 size);
extern void ICInvalidateRange(void *address, u32 size);

void __OSInitSystemCall(void)
{
    void *address = (void *)0x80000C00;

    memcpy(address, __OSSystemCallVectorStart,
           (u32)(__OSSystemCallVectorEnd - __OSSystemCallVectorStart));
    DCFlushRangeNoSync(address, 0x100);
    __sync();
    ICInvalidateRange(address, 0x100);
}
