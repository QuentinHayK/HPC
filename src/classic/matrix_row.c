#include "classic/matrix_row.h"

#include <err.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils/random.h"

#define LOOP_BEG(height, width)                                                \
    for (size_t i = 0; i < height; ++i)                                        \
        for (size_t j = 0; j < width; ++j)                                     \
        {
#define LOOP_END() }

matrix_row *matrix_row_create(const size_t height, const size_t width)
{
    matrix_row *matrix = malloc(sizeof(struct matrix_row));
    if (!matrix)
        perror("malloc"), errx(EXIT_FAILURE, NULL);

    matrix->width = width;
    matrix->height = height;
    double **data = malloc(height * sizeof(double *));
    if (!data)
    {
        free(matrix);
        perror("malloc"), errx(EXIT_FAILURE, NULL);
    }

    matrix->data = data;
    const size_t row_size = width * sizeof(double);
    for (size_t i = 0; i < height; i++)
    {
        data[i] = calloc(row_size, sizeof(double));
        if (!data[i])
        {
            for (size_t j = 0; j < i; j++)
                free(data[j]);

            free(data), free(matrix);
            perror(NULL), errx(EXIT_FAILURE, NULL);
        }
    }

    return matrix;
}

matrix_row *matrix_row_create_vec(const size_t height, const bool init,
                                  const double value)
{
    matrix_row *m = matrix_row_create(height, 1);
    if (init)
    {
        LOOP_BEG(height, 1)
        m->data[i][j] = value;
        LOOP_END()
        return m;
    }

    return m;
}

matrix_row *matrix_row_create_rnd_vec(const size_t height)
{
    matrix_row *m = matrix_row_create_vec(height, false, 0);
    LOOP_BEG(height, 1)
    m->data[i][j] = uniform_randd();
    LOOP_END()

    return m;
}

matrix_row *matrix_row_create_pos_sym(const size_t dim)
{
    matrix_row *m = matrix_row_create(dim, dim);
    for (size_t i = 0; i < dim; i++)
        for (size_t j = i; j < dim; j++)
        {
            m->data[i][j] = randd(0, 10);
            m->data[j][i] = m->data[i][j];
        }

    return m;
}

void matrix_row_destroy(matrix_row *matrix)
{
    const size_t height = matrix->height;
    double **data = matrix->data;
    for (size_t i = 0; i < height; ++i)
        free(data[i]);

    free(data), free(matrix);
}

matrix_row *matrix_row_copy(matrix_row *matrix)
{
    matrix_row *copy = matrix_row_create(matrix->height, matrix->width);
    if (!copy)
        return NULL;

    LOOP_BEG(matrix->height, matrix->width)
    copy->data[i][j] = matrix->data[i][j];
    LOOP_END()

    return copy;
}

void matrix_row_print(matrix_row *matrix)
{
    for (size_t i = 0; i < 5; ++i)
        putchar('=');
    putchar('\n');

    for (size_t i = 0; i < matrix->height; ++i)
    {
        putchar('|');
        for (size_t j = 0; j < matrix->width; ++j)
            printf(matrix->data[i][j] > 0 ? " %0.3f|" : "%0.3f|",
                   matrix->data[i][j]);
        putchar('\n');
    }

    for (size_t i = 0; i < 5; ++i)
        putchar('=');
    putchar('\n');
}

matrix_row *matrix_row_add(matrix_row *m1, const matrix_row *m2,
                           const bool inplace)
{
    const size_t height = m1->height;
    const size_t width = m2->width;
    if (height != m2->height || m1->width != width)
        errx(EXIT_FAILURE, "matrix_add: matrices dimensions are not equals");

    matrix_row *res = inplace ? m1 : matrix_row_create(height, width);
    double **d1 = m1->data;
    double **d2 = m2->data;
    double **d = res->data;
    LOOP_BEG(height, width)
    d[i][j] = d1[i][j] + d2[i][j];
    LOOP_END()

    return res;
}

matrix_row *matrix_row_sub(matrix_row *m1, const matrix_row *m2,
                           const bool inplace)
{
    const size_t height = m1->height;
    const size_t width = m2->width;
    if (height != m2->height || m1->width != width)
        errx(EXIT_FAILURE, "matrix_add: matrices dimensions are not equals");

    matrix_row *res = inplace ? m1 : matrix_row_create(height, width);
    double **d1 = m1->data;
    double **d2 = m2->data;
    double **d = res->data;
    LOOP_BEG(height, width)
    d[i][j] = d1[i][j] - d2[i][j];
    LOOP_END()

    return res;
}

matrix_row *matrix_row_mul(const matrix_row *m1, const matrix_row *m2)
{
    if (m1->width != m2->height)
        errx(EXIT_FAILURE, "matrix_mult: dimension error");

    const size_t height = m1->height;
    const size_t width = m2->width;
    const size_t common = m1->width;

    matrix_row *res = matrix_row_create(height, width);
    double **d1 = m1->data;
    double **d2 = m2->data;
    double **d = res->data;
    LOOP_BEG(height, width)
    for (size_t k = 0; k < common; ++k)
        d[i][j] += d1[i][k] * d2[k][j];
    LOOP_END()

    return res;
}

matrix_row *matrix_row_scalar_mul(matrix_row *m, const double a,
                                  const bool inplace)
{
    const size_t height = m->height;
    const size_t width = m->width;
    matrix_row *res = inplace ? m : matrix_row_create(height, width);
    double **data = m->data;
    double **data_res = res->data;
    LOOP_BEG(height, width)
    data_res[i][j] = a * data[i][j];
    LOOP_END()

    return res;
}

double matrix_row_dot(const matrix_row *m1, const matrix_row *m2)
{
    const size_t height = m1->height;
    const size_t width = m1->width;
    if (height != m2->height || width != m2->width)
        errx(EXIT_FAILURE, "matrix_dot: dimension error");

    double **d1 = m1->data;
    double **d2 = m2->data;
    double product = 0.f;
    LOOP_BEG(height, width)
    product += d1[i][j] * d2[i][j];
    LOOP_END()

    return product;
}

bool matrix_row_close_to(const matrix_row *m1, const matrix_row *m2,
                         const double tol)
{
    const size_t height = m1->height;
    const size_t width = m1->width;
    if (height != m2->height && width != m2->width)
        return false;

    double **d1 = m1->data;
    double **d2 = m2->data;
    LOOP_BEG(height, width)
    if (fabs(d1[i][j] - d2[i][j]) > tol * fmax(fabs(d2[i][j]), fabs(d1[i][j])))
        return false;
    LOOP_END()

    return true;
}

matrix_row *matrix_row_conj_grad(const matrix_row *A, matrix_row *b,
                                 const double epsilon)
{
    matrix_row *x = matrix_row_create_vec(A->height, true, 1);
    matrix_row *Ax = matrix_row_mul(A, x);
    matrix_row *r = matrix_row_sub(b, Ax, false);
    matrix_row_destroy(Ax);
    matrix_row *p = matrix_row_copy(r);

    // A . p_k
    matrix_row *Ap = NULL;
    // a_k . p_k
    matrix_row *ap = NULL;
    double dot_prod = matrix_row_dot(r, r);
    while (dot_prod > epsilon)
    // (void)epsilon;
    // for (size_t i = 0; i < A->width; i++)
    {
        // a_k = <r_k, r_k> / <p_k, Ap_k>
        double alpha =
            dot_prod / matrix_row_dot(p, (Ap = matrix_row_mul(A, p)));

        // x_{k + 1} = x_k + a_k p_k
        matrix_row_add(x, (ap = matrix_row_scalar_mul(p, alpha, false)), true);

        // r_{k + 1} = r_k - a_k A p_k
        matrix_row_sub(r, matrix_row_scalar_mul(Ap, alpha, true), true);

        // beta_k = <r_{k + 1}, r_{k + 1}> / <r_k, r_k>
        double tmp = matrix_row_dot(r, r);
        double beta = tmp / dot_prod;
        dot_prod = tmp;

        // p_{k + 1} = r_{k + 1} + beta_k p_k
        matrix_row_add(matrix_row_scalar_mul(p, beta, true), r, true);

        matrix_row_destroy(Ap);
        matrix_row_destroy(ap);
    }

    matrix_row_destroy(r);
    matrix_row_destroy(p);
    return x;
}
