/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi
 * event.c — keyboard / resize event polling (basic portable stub)
 * Licensed under Apache-2.0. Copyright (C) 2013-Current Fossil Logic.
 * -----------------------------------------------------------------------------
 */
#include "fossil/fi/event.h"
#include <string.h>
#include <stdio.h>
#include <errno.h>

#if defined(_WIN32) || defined(_WIN64)
#  include <windows.h>
#  include <conio.h>
#else
#  include <unistd.h>
#  include <sys/select.h>
#  include <termios.h>
#endif

/*
 * Polling contract for applications:
 *
 *   while (running) {
 *       while (fossil_fi_event_poll(term, &event))
 *           dispatch_event(&event);       // state / command handling
 *       reflow_if_terminal_changed();     // recalculate layout
 *       fossil_fi_refresh(term);          // redraw once, not per key
 *   }
 *
 * This file deliberately keeps event polling independent of rendering.  A
 * caller may use poll() for a non-blocking tick or wait() for the blocking
 * form, and should dispatch and reflow before refreshing the terminal.
 */
bool fossil_fi_event_poll(fossil_fi_terminal_t *this_term, fossil_fi_event_t *out)
{
    return fossil_fi_event_wait(this_term, out, 0);
}

bool fossil_fi_event_wait(fossil_fi_terminal_t *this_term,
                          fossil_fi_event_t *out,
                          int timeout_ms)
{
    if (!this_term || !out) return false;
    memset(out, 0, sizeof(*out));

#if defined(_WIN32) || defined(_WIN64)
    ULONGLONG deadline = 0;
    /*
     * _kbhit() only observes the console input queue and does not block.
     * Poll it in small bounded slices so a timed wait is not converted into
     * an indefinite wait, and a zero timeout remains a true non-blocking poll.
     */
    if (timeout_ms == 0) {
        if (!_kbhit()) return false;
    } else if (timeout_ms > 0) {
        deadline = GetTickCount64() + (ULONGLONG)timeout_ms;
        for (;;) {
            if (_kbhit()) break;

            ULONGLONG now = GetTickCount64();
            if (now >= deadline) return false;

            ULONGLONG remaining = deadline - now;
            DWORD slice = remaining < 10 ? (DWORD)remaining : 10;
            Sleep(slice);
        }
    } else {
        for (;;) {
            if (_kbhit()) break;
            Sleep(10);
        }
    }

    int ch = _getch();
    out->type = FOSSIL_FI_EVENT_KEY;
    if (ch == 0 || ch == 0xE0) {
        /* _getch() blocks for the scan code. Wait for it using the same
         * deadline as the initial key, otherwise a partial extended key can
         * turn a timed wait into an unbounded one. */
        while (!_kbhit()) {
            if (timeout_ms == 0) {
                out->data.key.key = FOSSIL_FI_KEY_UNKNOWN;
                return true;
            }
            if (timeout_ms > 0) {
                ULONGLONG now = GetTickCount64();
                if (now >= deadline) {
                    out->data.key.key = FOSSIL_FI_KEY_UNKNOWN;
                    return true;
                }
                ULONGLONG remaining = deadline - now;
                Sleep(remaining < 10 ? (DWORD)remaining : 10);
            } else {
                Sleep(10);
            }
        }
        ch = _getch();
        switch (ch) {
            case 72: out->data.key.key = FOSSIL_FI_KEY_UP; break;
            case 80: out->data.key.key = FOSSIL_FI_KEY_DOWN; break;
            case 75: out->data.key.key = FOSSIL_FI_KEY_LEFT; break;
            case 77: out->data.key.key = FOSSIL_FI_KEY_RIGHT; break;
            case 71: out->data.key.key = FOSSIL_FI_KEY_HOME; break;
            case 79: out->data.key.key = FOSSIL_FI_KEY_END; break;
            default: out->data.key.key = FOSSIL_FI_KEY_UNKNOWN; break;
        }
    } else if (ch == 13) {
        out->data.key.key = FOSSIL_FI_KEY_ENTER;
    } else if (ch == 27) {
        out->data.key.key = FOSSIL_FI_KEY_ESC;
    } else if (ch == 8) {
        out->data.key.key = FOSSIL_FI_KEY_BACKSPACE;
    } else if (ch == '\t') {
        out->data.key.key = FOSSIL_FI_KEY_TAB;
    } else {
        out->data.key.key = FOSSIL_FI_KEY_CHAR;
        out->data.key.codepoint = (uint32_t)ch;
    }
    return true;
#else
    fd_set fds;
    struct timeval tv;
    struct timeval *ptv = NULL;

    for (;;) {
        FD_ZERO(&fds);
        FD_SET(STDIN_FILENO, &fds);
        if (timeout_ms >= 0) {
            tv.tv_sec  = timeout_ms / 1000;
            tv.tv_usec = (timeout_ms % 1000) * 1000;
            ptv = &tv;
        } else {
            ptv = NULL;
        }

        int ready = select(STDIN_FILENO + 1, &fds, NULL, NULL, ptv);
        if (ready > 0) break;
        if (ready == 0) return false;
        if (errno != EINTR) return false;
        /* Interrupted waits are retried rather than reported as events. */
    }

    unsigned char buf[8];
    ssize_t n = read(STDIN_FILENO, buf, sizeof(buf));
    if (n <= 0) return false;

    out->type = FOSSIL_FI_EVENT_KEY;

    /* Escape sequences arrive in one or several reads.  Give a standalone ESC
       a short grace period to complete, while preserving ESC as a real key. */
    if (n == 1 && buf[0] == 0x1b) {
        fd_set esc_fds;
        FD_ZERO(&esc_fds);
        FD_SET(STDIN_FILENO, &esc_fds);
        struct timeval esc_tv = {0, 30000};
        if (select(STDIN_FILENO + 1, &esc_fds, NULL, NULL, &esc_tv) > 0) {
            ssize_t extra = read(STDIN_FILENO, buf + 1, sizeof(buf) - 1);
            if (extra > 0) n += extra;
        }
    }

    if (n == 1) {
        if (buf[0] == 0x1b) {
            out->data.key.key = FOSSIL_FI_KEY_ESC;
        } else if (buf[0] == '\n' || buf[0] == '\r') {
            out->data.key.key = FOSSIL_FI_KEY_ENTER;
        } else if (buf[0] == 0x7f || buf[0] == 0x08) {
            out->data.key.key = FOSSIL_FI_KEY_BACKSPACE;
        } else if (buf[0] == '\t') {
            out->data.key.key = FOSSIL_FI_KEY_TAB;
        } else {
            out->data.key.key = FOSSIL_FI_KEY_CHAR;
            out->data.key.codepoint = buf[0];
        }
        return true;
    }

    /* ANSI CSI (ESC [ ...) and application cursor (ESC O ...) sequences. */
    if (n >= 3 && buf[0] == 0x1b && (buf[1] == '[' || buf[1] == 'O')) {
        switch (buf[2]) {
            case 'A': out->data.key.key = FOSSIL_FI_KEY_UP; break;
            case 'B': out->data.key.key = FOSSIL_FI_KEY_DOWN; break;
            case 'C': out->data.key.key = FOSSIL_FI_KEY_RIGHT; break;
            case 'D': out->data.key.key = FOSSIL_FI_KEY_LEFT; break;
            case 'H': out->data.key.key = FOSSIL_FI_KEY_HOME; break;
            case 'F': out->data.key.key = FOSSIL_FI_KEY_END; break;
            default:  out->data.key.key = FOSSIL_FI_KEY_UNKNOWN; break;
        }
        return true;
    }

    /* Best-effort UTF-8 decoding for characters received in one read. */
    if ((buf[0] & 0x80u) != 0) {
        uint32_t cp = 0;
        ssize_t used = 0;
        if ((buf[0] & 0xE0u) == 0xC0u && n >= 2) {
            cp = ((uint32_t)(buf[0] & 0x1Fu) << 6) |
                 (uint32_t)(buf[1] & 0x3Fu);
            used = 2;
        } else if ((buf[0] & 0xF0u) == 0xE0u && n >= 3) {
            cp = ((uint32_t)(buf[0] & 0x0Fu) << 12) |
                 ((uint32_t)(buf[1] & 0x3Fu) << 6) |
                 (uint32_t)(buf[2] & 0x3Fu);
            used = 3;
        } else if ((buf[0] & 0xF8u) == 0xF0u && n >= 4) {
            cp = ((uint32_t)(buf[0] & 0x07u) << 18) |
                 ((uint32_t)(buf[1] & 0x3Fu) << 12) |
                 ((uint32_t)(buf[2] & 0x3Fu) << 6) |
                 (uint32_t)(buf[3] & 0x3Fu);
            used = 4;
        }
        if (used > 0) {
            out->data.key.key = FOSSIL_FI_KEY_CHAR;
            out->data.key.codepoint = cp;
            return true;
        }
    }

    out->data.key.key = FOSSIL_FI_KEY_UNKNOWN;
    return true;
#endif
}
