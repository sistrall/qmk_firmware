//
// Created by Thomas Haukland on 25/03/2023.
//

// Implemented weakly in default_encoder.c; override it by dropping an
// `encoder.c` into your keymap and adding `SRC += encoder.c` to its rules.mk.
void fix_encoder_action(matrix_row_t current_matrix[]);
