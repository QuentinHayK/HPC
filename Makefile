CC = gcc
CPPFLAGS = -DBENCH_DONT_NORMALIZE
CFLAGS = -Wall -Wextra -Werror -Wvla -pedantic -Iinclude
LDFLAGS = -lm

DIRS = classic
BUILD_DIR = build
VPATH = src

UTILS_SRCS = random.c \
	parsing.c
BASE_SRCS = matrix_row.c \
	matrix_block.c \
	matrix_sparse.c
$(foreach dir, ${DIRS}, $(eval ${dir}_SRCS := $(addprefix ${dir}/, ${BASE_SRCS}) $(addprefix utils/, ${UTILS_SRCS})))
SRCS = main.c test.c $(foreach dir, ${DIRS}, ${${dir}_SRCS})
$(foreach dir, ${DIRS}, $(eval ${dir}_OBJS := $(addprefix build/, $(${dir}_SRCS:.c=.o))))
OBJS = main.o test.o $(foreach dir, ${DIRS}, ${${dir}_OBJS})
TARGET = main

all: ${TARGET}

release: CFLAGS += -O3 -march=native
release: ${TARGET}

${TARGET}: ${OBJS}
	${CC} -o $@ $^ ${LDFLAGS}

define LINK_RULE
${1}: ${${1}_OBJS}
	${CC} -o $$@ $$^ ${LDFLAGS}
endef

$(foreach dir, ${DIRS}, $(eval $(call LINK_RULE,${dir})))

define COMPILE_RULE
${BUILD_DIR}/${1}/%.o: ${1}/%.c
	@mkdir -p ${BUILD_DIR}/${1}
	${CC} ${CPPFLAGS} ${CFLAGS} -c $$< -o $$@
endef

$(foreach dir, ${DIRS}, $(eval $(call COMPILE_RULE,${dir})))

${BUILD_DIR}/utils/%.o: src/utils/%.c
	@mkdir -p ${BUILD_DIR}/utils
	${CC} ${CPPFLAGS} ${CFLAGS} -c $^ -o $@

${BUILD_DIR}/%.o: src/%.c
	${CC} ${CPPFLAGS} ${CFLAGS} -c $^ -o $@

debug: CFLAGS += -fsanitize=address -g
debug: LDFLAGS += -fsanitize=address
debug: ${OBJS}
	${CC} -o $@ $^ ${LDFLAGS}

clean:
	${RM} -r ${BUILD_DIR}

bclean:
	${RM} ${TARGET} debug ${DIRS}

fclean: clean bclean

.PHONY: all clean
