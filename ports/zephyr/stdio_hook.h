// SPDX-License-Identifier: MIT
//
// An application's own REPL stream (CONFIG_MICROPY_STDIO_HOOK): while it is active, the REPL's
// input and output go through it instead of the console UART or console subsystem. Used by the
// ESP-SDR multiapp host to give the REPL to an SSH session.
#ifndef MICROPY_INCLUDED_ZEPHYR_STDIO_HOOK_H
#define MICROPY_INCLUDED_ZEPHYR_STDIO_HOOK_H

#include <stddef.h>
#include "py/mpconfig.h"

#define MP_HAL_STDIO_HOOK_INACTIVE (-2)

struct mp_hal_stdio_hook {
    // The next input byte (0..255), -1 when there is none yet, or MP_HAL_STDIO_HOOK_INACTIVE
    // when the hook has no stream at the moment: the port then reads its console.
    int (*rx)(void);
    // 1 when rx() would return a byte, 0 when not, MP_HAL_STDIO_HOOK_INACTIVE as above.
    int (*poll)(void);
    // Writes the bytes to the stream and returns how many it took: all of them, unless the
    // stream ended meanwhile (the port writes the rest to its console). 0 when not active. It
    // may wait for room, but must give up when the stream ends.
    mp_uint_t (*tx)(const char *str, mp_uint_t len);
};

// Set by the application; NULL (the default) keeps the console. With CONFIG_MICROPY_STDIO_HOOK the
// port's own console output goes to the zephyr,shell-uart port when the board chooses one.
extern const struct mp_hal_stdio_hook *volatile mp_hal_stdio_hook;

#endif // MICROPY_INCLUDED_ZEPHYR_STDIO_HOOK_H
