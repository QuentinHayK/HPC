#ifndef MATRIX_PROTO_H
#define MATRIX_PROTO_H

#include <stdbool.h>
#include <stddef.h>

#define MATRIX_DECL_STRUCT(Name) typedef struct Name Name;

#define MATRIX_DECL_LIFETIME(Name)                                             \
    Name *Name##_create(const size_t height, const size_t width);              \
    Name *Name##_create_vec(const size_t height, const bool init,              \
                            const double value);                               \
    Name *Name##_create_rnd_vec(const size_t height);                          \
    Name *Name##_create_pos_sym(const size_t dim);                             \
    void Name##_destroy(Name *matrix);

#define MATRIX_DECL_OPERATIONS(Name)                                           \
    Name *Name##_add(Name *m1, const Name *m2, const bool inplace);            \
    Name *Name##_sub(Name *m1, const Name *m2, const bool inplace);            \
    Name *Name##_mul(const Name *m1, const Name *m2);                          \
    Name *Name##_scalar_mul(Name *m, const double value, const bool inplace);  \
    double Name##_dot(const Name *m1, const Name *m2);

#define MATRIX_DECL_TEST(Name)                                                 \
    bool Name##_close_to(const Name *m1, const Name *m2, const double tol);

#define MATRIX_DECL_UTILS(Name)                                                \
    void Name##_init(Name *m);                                                 \
    Name *Name##_copy(Name *m);                                                \
    void Name##_print(Name *m);

#define MATRIX_DECL_ALGO(Name)                                                 \
    Name *Name##_conj_grad(const Name *A, Name *b, const double epsilon);

#define MATRIX_DECL(Name)                                                      \
    MATRIX_DECL_STRUCT(Name)                                                   \
    MATRIX_DECL_LIFETIME(Name)                                                 \
    MATRIX_DECL_OPERATIONS(Name)                                               \
    MATRIX_DECL_TEST(Name)                                                     \
    MATRIX_DECL_UTILS(Name)                                                    \
    MATRIX_DECL_ALGO(Name)

#endif /* !MATRIX_PROTO_H */
