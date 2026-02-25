#include <getopt.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "utils/parsing.h"
#include "utils/test.h"

void help(char *argv0)
{
    printf("Usage: %s [OPTIONS]\n\n", argv0);
    printf("Options:\n");
    printf("  -t, --type TYPE          specify the matrix type: "
           "(row|blk|spa|csr|all)\n");
    printf("  -r, --range BEG:END      specify the range of dimension of "
           "matrices\n");
    printf("  -s, --strategy STRATEGY  use computing startegy: (no|mpi|opm)\n");
    printf("  -n, --batch N            Number of tests per dimensions\n");
    printf("  -h, --help               show this help message and exit\n");
    printf("  -p, --print              print statistics of benchmark\n");
    printf("Examples:\n");
    printf("  # Generate a matrix with type, dimension, and strategy\n");
    printf("  %s --type row --dimension 30 --strategy mpi\n\n", argv0);
    printf("  # Run benchmark mode (exclusive)\n");
    printf("  %s --benchmark\n\n", argv0);
    printf("  # Show help\n");
    printf("  %s --help\n", argv0);
}

int main(int argc, char **argv)
{
    static struct option options[] = { { "type", required_argument, 0, 't' },
                                       { "range", required_argument, 0, 'r' },
                                       { "strategy", required_argument, 0,
                                         's' },
                                       { "batch", required_argument, 0, 'n' },
                                       { "print", no_argument, 0, 'p' },
                                       { "help", no_argument, 0, 'h' },
                                       { NULL, 0, NULL, 0 } };

    enum matrix_type type = TYPE_ALL_MAT;
    enum strategy strat = STRAT_NO;
    size_t start_dim = 1;
    size_t end_dim = 100;
    size_t batch = 100;
    bool print = false;
    char opt;
    while ((opt = getopt_long(argc, argv, "trsnph", options, NULL)) != -1)
    {
        switch (opt)
        {
        case 't':
            if ((type = parse_type(optarg)) == TYPE_INVALID)
                return EXIT_FAILURE;
            break;
        case 'r':
            if (parse_range(optarg, &start_dim, &end_dim))
                return EXIT_FAILURE;
            break;
        case 's':
            if ((strat = parse_strategy(optarg)) == STRAT_INVALID)
                return EXIT_FAILURE;
            break;
        case 'n':
            if ((batch = parse_batch(optarg)) == 0)
                return EXIT_FAILURE;
            break;
        case 'p':
            print = true;
            break;
        case 'h':
            help(argv[0]);
            return EXIT_SUCCESS;
        }
    }

    launch(type, strat);
    run(start_dim, end_dim, batch, print);

    return EXIT_SUCCESS;
}
