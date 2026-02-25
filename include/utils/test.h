#ifndef TEST_H
#define TEST_H

#include <stdbool.h>
#include <stddef.h>

#include "utils/parsing.h"

void launch(enum matrix_type type, enum strategy strat);
void run(size_t start, size_t end, size_t batch, bool print);

#endif /* !TEST_H */
