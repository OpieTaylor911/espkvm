/*
 * SPDX-FileCopyrightText: 2026 Evgenij Spitsyn and K7BATKVM-Secure contributors
 * SPDX-License-Identifier: Apache-2.0
 *
 * Compact monochrome K7BAT KVM wordmark for the on-device display. The selected
 * radio logo is wide raster artwork, so the display uses a legible 5x5 pixel
 * rendering of the same K7BAT KVM name.
 */
#pragma once

#include <stdint.h>

static const uint8_t logo_K[5] = {0x11, 0x12, 0x1C, 0x12, 0x11};
static const uint8_t logo_7[5] = {0x1F, 0x01, 0x02, 0x04, 0x04};
static const uint8_t logo_B[5] = {0x1E, 0x11, 0x1E, 0x11, 0x1E};
static const uint8_t logo_A[5] = {0x0E, 0x11, 0x1F, 0x11, 0x11};
static const uint8_t logo_T[5] = {0x1F, 0x04, 0x04, 0x04, 0x04};
static const uint8_t logo_V[5] = {0x11, 0x11, 0x11, 0x0A, 0x04};
static const uint8_t logo_M[5] = {0x11, 0x1B, 0x15, 0x11, 0x11};

static const uint8_t *const logo_grid[2][5] = {
    {logo_K, logo_7, logo_B, logo_A, logo_T},
    {logo_K, logo_V, logo_M, 0, 0},
};

#define LOGO_COLS 29 /* five glyphs, then three glyphs, with one-column gaps */
#define LOGO_ROWS 11 /* 5 + gap + 5 */

/* Is the logo pixel at grid (col, row) lit? */
static inline int logo_px(int col, int row)
{
    if (col < 0 || col >= LOGO_COLS || row < 0 || row >= LOGO_ROWS) {
        return 0;
    }
    const int lr = row / 6, rr = row % 6;
    if (rr > 4) {
        return 0;
    }
    if (lr == 0) {
        const int li = col / 6, lc = col % 6;
        if (li >= 5 || lc > 4) {
            return 0;
        }
        return (logo_grid[0][li][rr] >> (4 - lc)) & 1;
    }
    if (col < 9) {
        return 0;
    }
    const int li = (col - 9) / 6, lc = (col - 9) % 6;
    if (li >= 3 || lc > 4 || logo_grid[1][li] == NULL) {
        return 0;
    }
    return (logo_grid[1][li][rr] >> (4 - lc)) & 1;
}
