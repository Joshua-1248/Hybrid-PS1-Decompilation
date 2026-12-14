/* Unverified M2C draft; not matching C. */
s32 highaddr_math_helper_8009d648(s32 arg0, s32 arg1) {
    u32 temp_a0;

    temp_a0 = (u32) arg0 >> 3;
    if (arg0 < 0x8000) {
        return M2C_ERROR(/* Read from unset register $v0 */) + *(0x8009391C + (temp_a0 * 2));
    }
    if ((s32) temp_a0 < 0x10000) {
        return M2C_ERROR(/* Read from unset register $v0 */) + *(0x8009591C + ((temp_a0 >> 5) * 2));
    }
    if (arg1 < 0x91000) {
        return M2C_ERROR(/* Read from unset register $v0 */) + 0x3FB;
    }
    if (arg1 < 0xBB000) {
        return M2C_ERROR(/* Read from unset register $v0 */) + 0x3FC;
    }
    if (arg1 < 0x105000) {
        return M2C_ERROR(/* Read from unset register $v0 */) + 0x3FD;
    }
    if (arg1 < 0x1B3000) {
        return M2C_ERROR(/* Read from unset register $v0 */) + 0x3FE;
    }
    if (arg1 < 0x517000) {
        return M2C_ERROR(/* Read from unset register $v0 */) + 0x3FF;
    }
    return M2C_ERROR(/* Read from unset register $v0 */) + 0x400;
}
