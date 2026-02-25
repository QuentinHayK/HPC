#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <time.h>

#include "bench.h"
#include "classic/matrix_block.h"
// #include "classic/matrix_csr.h"
#include "classic/matrix_row.h"
#include "classic/matrix_sparse.h"
#include "utils/parsing.h"

static enum matrix_type mat_type = TYPE_ALL_MAT;
static enum strategy strategy = STRAT_NO;

void launch(enum matrix_type type, enum strategy strat)
{
    mat_type = type;
    strategy = strat;
}

void run(size_t start, size_t end, size_t batch, bool print);

void run_all(size_t start, size_t end, size_t batch, bool print)
{
    for (enum matrix_type t = TYPE_ROW_PTR; t < TYPE_ALL_MAT; t++)
        run(start, end, batch, print);
}

char *type_to_str(enum matrix_type type)
{
    switch (type)
    {
    case TYPE_ROW_PTR:
        return "row_based";
    case TYPE_CON_BLK:
        return "contiguous_block";
    case TYPE_SPA_MAT:
        return "sparse";
    case TYPE_CSR_MAT:
        return "csr";
    default:
        return "ERROR";
    }
}

void run(size_t start, size_t end, size_t batch, bool print)
{
    if (mat_type == TYPE_ALL_MAT)
    {
        run_all(start, end, batch, print);
        return;
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    int c = 0;
    int inc = 1;
    double err = 1e-7;
    for (size_t dim = start; dim < end; dim += inc)
    {
        char name[100] = { '\0' };
        sprintf(name, "%s;%zuX%zu;%d/%d/%d_%d:%d:%d", type_to_str(mat_type),
                dim, dim, t->tm_mday, t->tm_mon + 1, t->tm_year + 1900,
                t->tm_hour, t->tm_min, t->tm_sec);
        switch (mat_type)
        {
        case TYPE_ROW_PTR:
            BENCH(name, 4, batch)
            {
                matrix_row *A = matrix_row_create_pos_sym(dim);
                matrix_row *b = matrix_row_create_rnd_vec(dim);

                matrix_row *x = matrix_row_conj_grad(A, b, err);
                matrix_row *Ax = matrix_row_mul(A, x);
                matrix_row_close_to(Ax, b, err);

                matrix_row_destroy(Ax);
                matrix_row_destroy(A);
                matrix_row_destroy(b);
                matrix_row_destroy(x);
            }
            break;
        case TYPE_CON_BLK:
            BENCH(name, 4, batch)
            {
                matrix_blk *A = matrix_blk_create_pos_sym(dim);
                matrix_blk *b = matrix_blk_create_rnd_vec(dim);

                matrix_blk *x = matrix_blk_conj_grad(A, b, err);
                matrix_blk *Ax = matrix_blk_mul(A, x);
                matrix_blk_close_to(Ax, b, err);

                matrix_blk_destroy(Ax);
                matrix_blk_destroy(A);
                matrix_blk_destroy(b);
                matrix_blk_destroy(x);
            }
            break;
        case TYPE_SPA_MAT:
            BENCH(name, 4, batch)
            {
                matrix_sparse *A = matrix_sparse_create_pos_sym(dim);
                matrix_sparse *b = matrix_sparse_create_rnd_vec(dim);

                matrix_sparse *x = matrix_sparse_conj_grad(A, b, err);
                matrix_sparse *Ax = matrix_sparse_mul(A, x);
                matrix_sparse_close_to(Ax, b, err);

                matrix_sparse_destroy(Ax);
                matrix_sparse_destroy(A);
                matrix_sparse_destroy(b);
                matrix_sparse_destroy(x);
            }
            break;
        case TYPE_CSR_MAT:
            /*
            BENCH(name, 4, batch)
            {
                matrix_csr *A = matrix_csr_create_pos_sym(dim);
                matrix_csr *b = matrix_csr_create_rnd_vec(dim);

                matrix_csr *x = matrix_csr_conj_grad(A, b, err);
                matrix_csr *Ax = matrix_csr_mul(A, x);
                matrix_csr_close_to(Ax, b, err);

                matrix_csr_destroy(Ax);
                matrix_csr_destroy(A);
                matrix_csr_destroy(b);
                matrix_csr_destroy(x);
            }
            */
            break;
        default:
            break;
        }

        c++;
        if (c == 10)
        {
            c = 1;
            inc *= 10;
        }
    }
    bench_done();
}
