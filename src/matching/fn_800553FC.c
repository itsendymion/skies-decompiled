typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;

extern u8 battle_state[];

void battle_object_local_to_world(void *arg0, void *arg1, void *arg2);
void battle_command_task_abort_check(void *arg0, u8 *arg1);
void battle_vector_copy(void *arg0, void *arg1);

/*
 * "OFFSET MOVE" task: at the start frame, move the target to the
 * config offset transformed through it (saving the old position); at
 * the end frame, restore it and finish.
 */
void battle_command_offset_move_task(u8 *arg0) {
    u8 *work;
    u8 temp[0x10];
    u8 *obj;
    u8 *flags;

    work = *(u8 **)(arg0 + 0x24);
    switch (arg0[0x19]) {
        case 0:
            if (*(u16 *)(work + 0x0) != *(s16 *)(*(u8 **)(work + 0x14) + 0x14)) {
                break;
            }

            /* Save the target position. */
            battle_vector_copy(*(u8 **)(*(u8 **)(work + 0x4) + 0x24) + 0x1C, work + 0x8);
            /* Offset (config +0x18) in target space -> world. */
            battle_object_local_to_world(*(u8 **)(work + 0x14) + 0x18, temp, *(void **)(work + 0x4));
            battle_vector_copy(temp, *(u8 **)(*(u8 **)(work + 0x4) + 0x24) + 0x1C);

            obj = *(u8 **)(*(u8 **)(work + 0x4) + 0x24);
            flags = *(u8 **)(obj + 0x4C);
            *(u32 *)(flags + 0xF0) |= 0x40000000;
            arg0[0x19] = 1;
            /* fallthrough */
        case 1:
            /* End frame reached: restore the position. */
            if (*(u16 *)(work + 0x0) == *(s16 *)(*(u8 **)(work + 0x14) + 0x16)) {
                battle_vector_copy(work + 0x8, *(u8 **)(*(u8 **)(work + 0x4) + 0x24) + 0x1C);

                obj = *(u8 **)(*(u8 **)(work + 0x4) + 0x24);
                flags = *(u8 **)(obj + 0x4C);
                *(u32 *)(flags + 0xF0) &= ~0x40000000;
                arg0[0x19] = 0xFA;
            }
            break;
        case 0xF9:
        case 0xFA:
            arg0[0x18] |= 0x40;
            *(u32 *)(battle_state + 0x1C4) -= 1;
            return;
    }

    *(u16 *)(work + 0x0) += 1;
    battle_command_task_abort_check(*(void **)(work + 0x14), arg0 + 0x19);
}
