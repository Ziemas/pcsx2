// SPDX-FileCopyrightText: 2002-2026 PCSX2 Dev Team
// SPDX-License-Identifier: GPL-3.0+

#include "input-keymap.h"

#include <cassert>
#include <map>

#include "scancode_map_linux_to_qnum.cpp.inc"

int qemu_input_linux_to_scancode(unsigned int lnx, bool down, int *codes)
{
    int keycode = lnx < code_map_linux_to_qnum.size() ?
                  code_map_linux_to_qnum[lnx] : 0;
    int count = 0;

    if (lnx == KEY_PAUSE) {
        /* specific case */
        int v = down ? 0 : 0x80;
        codes[count++] = 0xe1;
        codes[count++] = 0x1d | v;
        codes[count++] = 0x45 | v;
        return count;
    }
    if (keycode & SCANCODE_GREY) {
        codes[count++] = SCANCODE_EMUL0;
        keycode &= ~SCANCODE_GREY;
    }
    if (!down) {
        keycode |= SCANCODE_UP;
    }
    codes[count++] = keycode;

    return count;
}
