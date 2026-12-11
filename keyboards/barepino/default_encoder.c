// Encoder handling for the barepino.
//
// The encoder is wired into the matrix rather than to QMK's encoder driver, so
// it is decoded here and its matrix row is cleared before the row reaches the
// keymap.
//
// Everything below is a *weak* fallback: a keymap that wants different encoder
// behaviour ships its own `encoder.c` defining `fix_encoder_action` and adds
// `SRC += encoder.c` to its rules.mk, which wins at link time. The file is
// deliberately not named `encoder.c` so that a keymap-level `encoder.c` never
// collides with it on VPATH.
//
// Adapted from the cheapino by Thomas Haukland (@tompi).

#include "matrix.h"
#include "quantum.h"
#include "encoder.h"

#define COL_SHIFTER ((uint16_t)1)

#define ENC_ROW 3
#define ENC_A_COL 2
#define ENC_B_COL 4
#define ENC_BUTTON_COL 0

static bool colABPressed   = false;
static bool encoderPressed = false;

static void clicked(void) {
    tap_code(KC_MPLY);
}

static void turned(bool clockwise) {
    tap_code(clockwise ? KC_VOLU : KC_VOLD);
}

__attribute__((weak)) void fix_encoder_action(matrix_row_t current_matrix[]) {
    matrix_row_t encoder_row = current_matrix[ENC_ROW];

    if (encoder_row & (COL_SHIFTER << ENC_BUTTON_COL)) {
        encoderPressed = true;
    } else {
        // Only trigger click on release
        if (encoderPressed) {
            encoderPressed = false;
            clicked();
        }
    }

    // Check which way the encoder is turned:
    bool colA = encoder_row & (COL_SHIFTER << ENC_A_COL);
    bool colB = encoder_row & (COL_SHIFTER << ENC_B_COL);

    if (colA && colB) {
        colABPressed = true;
    } else if (colA) {
        if (colABPressed) {
            // A+B followed by A means clockwise
            colABPressed = false;
            turned(true);
        }
    } else if (colB) {
        if (colABPressed) {
            // A+B followed by B means counter-clockwise
            colABPressed = false;
            turned(false);
        }
    }
    current_matrix[ENC_ROW] = 0;
}
