/**
 * -----------------------------------------------------------------------------
 * Project: Fossil Logic — Fossil Fi (Friendly Interface)
 *
 * Low-level terminal abstraction. Handles raw mode, alternate screen buffer,
 * cursor visibility, terminal size queries, and basic ANSI output.
 * Designed to be the foundation that eventually absorbs the TUI helpers
 * currently present in fossil-io.
 *
 * Licensed under the Apache License, Version 2.0.
 * Author: Michael Gene Brockus (Dreamer)
 * Copyright (C) 2013-Current Fossil Logic. All rights reserved.
 * -----------------------------------------------------------------------------
 */
#ifndef FOSSIL_FI_TERMINAL_H
#define FOSSIL_FI_TERMINAL_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ------------------------------------------------------------
 * Terminal state
 * ------------------------------------------------------------ */

/**
 * Per-instance terminal state.
 *
 * Raw-mode, alternate-screen, cursor, and terminal-size state is kept on
 * this object rather than in process-wide statics.  This allows multiple
 * Terminal instances to be enabled and restored independently.
 *
 * @field rows      Most recently queried terminal row count.
 * @field cols      Most recently queried terminal column count.
 * @field raw_mode  True after raw/cooked mode handling is active.
 * @field alt_screen True while the alternate screen sequence is active.
 * @field cursor_visible True when the cursor is not known to be hidden.
 * @field platform  Opaque, instance-owned native terminal state.
 *                  Initialised by fossil_fi_terminal_init() and released by
 *                  fossil_fi_terminal_shutdown(); callers must not access or
 *                  free it directly.
 */
typedef struct fossil_fi_terminal {
    int     rows;
    int     cols;
    bool    raw_mode;
    bool    alt_screen;
    bool    cursor_visible;
    void   *platform;
} fossil_fi_terminal_t;

/**
 * @brief Initialise a terminal context and prepare it for TUI use.
 * @param this_term Terminal context to initialise.  May be newly allocated or
 *                  part of another object, but must not be NULL.
 * @return 0 on success, negative on error.
 * @note Allocates opaque per-instance platform state, resets all mode flags,
 *       marks the cursor as visible, and queries the initial terminal size.
 *       Platform input/output state is saved only when the matching mode is
 *       changed, allowing separate contexts to restore their own state.
 */
int32_t fossil_fi_terminal_init(fossil_fi_terminal_t *this_term);

/**
 * @brief Restore the terminal and release instance-owned resources.
 * @param this_term Terminal context to shut down.  NULL is ignored.
 * @return Nothing.
 * @note Restores the alternate screen, raw/cooked mode, and cursor visibility
 *       that were changed through this instance, then frees its opaque platform
 *       state.  The function is safe only after init and may be called once.
 */
void fossil_fi_terminal_shutdown(fossil_fi_terminal_t *this_term);

/**
 * @brief Enter or leave raw mode.
 * @param this_term Initialised terminal context to update.
 * @param enable True to enable raw mode, false to restore cooked mode.
 * @return 0 on success, negative on error.
 * @note On success, raw_mode tracks the active state.  Native input state is
 *       saved per instance and restored only for that instance.  Repeated calls
 *       with the same enable value are no-ops.
 */
int32_t fossil_fi_terminal_set_raw(fossil_fi_terminal_t *this_term, bool enable);

/**
 * @brief Enter or leave the alternate screen buffer.
 * @param this_term Initialised terminal context to update.
 * @param enable True to enter the alternate screen, false to leave it.
 * @return 0 on success, negative on error.
 * @note Uses the ANSI ?1049h/?1049l sequences and updates alt_screen only
 *       after the requested sequence is written successfully.
 */
int32_t fossil_fi_terminal_set_alt_screen(fossil_fi_terminal_t *this_term, bool enable);

/**
 * @brief Show or hide the terminal cursor.
 * @param this_term Initialised terminal context to update.
 * @param visible True to show the cursor, false to hide it.
 * @return Nothing.
 * @note Uses ANSI cursor-visibility sequences and updates cursor_visible only
 *       after the sequence is written successfully.  Repeated calls are
 *       not normally harmful, but shutdown restores a hidden cursor.
 */
void fossil_fi_terminal_set_cursor_visible(fossil_fi_terminal_t *this_term, bool visible);

/**
 * @brief Move the hardware cursor to a 1-based screen position.
 * @param this_term Initialised terminal context to use.
 * @param row Row position; values below 1 are clamped to 1.
 * @param col Column position; values below 1 are clamped to 1.
 * @return Nothing.
 * @note Uses the classic ANSI row/column H sequence.
 */
void fossil_fi_terminal_move_cursor(fossil_fi_terminal_t *this_term, int row, int col);

/**
 * @brief Query the current terminal size.
 * @param this_term Initialised terminal context whose dimensions are updated.
 * @return 0 on success, negative on error.
 * @note On terminals, attempts standard output, error, and input descriptors
 *       before falling back to COLUMNS/LINES or 80x24.  On success, rows and
 *       cols always contain positive dimensions.
 */
int32_t fossil_fi_terminal_query_size(fossil_fi_terminal_t *this_term);

/**
 * @brief Write raw bytes to the terminal.
 * @param this_term Initialised terminal context to write through.
 * @param data Byte buffer to write.  NULL is accepted only when len is zero.
 * @param len Number of bytes to write.
 * @return 0 on success, negative on error; no byte count is returned.
 * @note Writes until all bytes are submitted or an error occurs, then flushes
 *       stdout.  It is suitable for ANSI escape sequences and other control data.
 */
int32_t fossil_fi_terminal_write(fossil_fi_terminal_t *this_term, const char *data, size_t len);

/**
 * @brief Write a null-terminated string to the terminal.
 * @param this_term Initialised terminal context to write through.
 * @param str Null-terminated string to write.  NULL is invalid.
 * @return 0 on success, negative on error; no byte count is returned.
 * @note The terminating null byte is not written.
 */
int32_t fossil_fi_terminal_puts(fossil_fi_terminal_t *this_term, const char *str);

/**
 * @brief Clear the visible terminal screen.
 * @param this_term Initialised terminal context to use.
 * @return Nothing.
 * @note Writes the ANSI clear-screen and cursor-home sequences.  The call is
 *       ignored when this_term is NULL.
 */
void fossil_fi_terminal_clear(fossil_fi_terminal_t *this_term);

#ifdef __cplusplus
} /* extern "C" */

#include <string>

namespace fossil::fi {

    /**
     * C++ wrapper for the low-level terminal abstraction.
     */
    class Terminal {
    public:
        /**
         * @brief Initialise the terminal context.
         * @param None.
         * @return Nothing.
         * @note Queries the terminal size and prepares the context for use.
         */
        Terminal() { fossil_fi_terminal_init(&term_); }

        /**
         * @brief Shut down the terminal context.
         * @param None.
         * @return Nothing.
         * @note Restores all terminal modes changed through this context.
         */
        ~Terminal() { fossil_fi_terminal_shutdown(&term_); }

        Terminal(const Terminal&) = delete;
        Terminal& operator=(const Terminal&) = delete;

        /**
         * @brief Enter or leave raw mode.
         * @param enable True to enable raw mode; false to restore cooked mode.
         * @return 0 on success, negative on error.
         * @note Updates the context's raw-mode state on success.
         */
        int32_t set_raw(bool enable) { return fossil_fi_terminal_set_raw(&term_, enable); }

        /**
         * @brief Enter or leave the alternate screen buffer.
         * @param enable True to enter the alternate screen; false to leave it.
         * @return 0 on success, negative on error.
         * @note Intended for full-screen terminal interfaces.
         */
        int32_t set_alt_screen(bool enable) { return fossil_fi_terminal_set_alt_screen(&term_, enable); }

        /**
         * @brief Show or hide the terminal cursor.
         * @param visible True to show the cursor; false to hide it.
         * @return Nothing.
         * @note Updates the context's cursor-visibility state.
         */
        void set_cursor_visible(bool visible) { fossil_fi_terminal_set_cursor_visible(&term_, visible); }

        /**
         * @brief Move the hardware cursor to a screen position.
         * @param row 1-based row position.
         * @param col 1-based column position.
         * @return Nothing.
         * @note Coordinates follow classic ANSI conventions.
         */
        void move_cursor(int row, int col) { fossil_fi_terminal_move_cursor(&term_, row, col); }

        /**
         * @brief Query the current terminal size.
         * @param None.
         * @return 0 on success, negative on error.
         * @note Updates the context's row and column dimensions.
         */
        int32_t query_size() { return fossil_fi_terminal_query_size(&term_); }

        /**
         * @brief Write raw bytes to the terminal.
         * @param data Byte buffer to write.
         * @param len Number of bytes to write.
         * @return Number of bytes written, or a negative value on error.
         * @note Useful for escape sequences and terminal control data.
         */
        int32_t write(const char *data, size_t len) { return fossil_fi_terminal_write(&term_, data, len); }

        /**
         * @brief Write a null-terminated string to the terminal.
         * @param this_term Terminal context to write through.
         * @param str Null-terminated string to write.
         * @return Number of bytes written, or a negative value on error.
         * @note The terminating null byte is not written.
         */
        int32_t puts(const char *str) { return fossil_fi_terminal_puts(&term_, str); }

        /**
         * @brief Write a C++ string to the terminal.
         * @param s String to write.
         * @return Number of bytes written, or a negative value on error.
         * @note The terminating null byte is not written.
         */
        int32_t puts(const std::string& s) { return fossil_fi_terminal_puts(&term_, s.c_str()); }

        /**
         * @brief Clear the visible terminal screen.
         * @param None.
         * @return Nothing.
         * @note Uses ANSI or a platform-equivalent operation.
         */
        void clear() { fossil_fi_terminal_clear(&term_); }

        /**
         * @brief Get the terminal row count.
         * @param None.
         * @return The current number of terminal rows.
         * @note The value is updated by initialisation or a size query.
         */
        int rows() const { return term_.rows; }

        /**
         * @brief Get the terminal column count.
         * @param None.
         * @return The current number of terminal columns.
         * @note The value is updated by initialisation or a size query.
         */
        int cols() const { return term_.cols; }

        /**
         * @brief Get a mutable handle to the underlying terminal context.
         * @param None.
         * @return A pointer to the underlying terminal context.
         * @note The returned pointer remains owned by the Terminal object.
         */
        fossil_fi_terminal_t* handle() { return &term_; }

        /**
         * @brief Get a const handle to the underlying terminal context.
         * @param None.
         * @return A const pointer to the underlying terminal context.
         * @note The returned pointer remains owned by the Terminal object.
         */
        const fossil_fi_terminal_t* handle() const { return &term_; }

    private:
        fossil_fi_terminal_t term_{};
    };

} /* namespace fossil::fi */

#endif /* __cplusplus */

#endif /* FOSSIL_FI_TERMINAL_H */
