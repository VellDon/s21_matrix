CC := gcc
CFLAGS := -Wall -Werror -Wextra -std=c11 -D_POSIX_C_SOURCE=200809L
TFLAGS := -g $(CFLAGS) -fsanitize=address -g
GFLAGS := -fprofile-arcs -ftest-coverage
LFLAGS := -lsubunit -lrt -lpthread -lm
LIBS := -lcheck

TARGET := s21_matrix.a
SRC := $(wildcard s21_*.c)
OBJ := $(patsubst %.c,%.o, ${SRC})
TSRC := $(wildcard ./tests/s21_*.c)
OS := $(shell uname -s)

.PHONY: all clean test gcov_report cpp clang rebuild

all: $(TARGET)

$(TARGET): ${SRC}
	$(CC) -c $(CFLAGS) $(SRC)
	ar rc $@ $(OBJ)
	ranlib $@
	cp $@ lib$@

test: $(TARGET)
ifeq ($(OS), Darwin)
	${CC} $(CFLAGS) ${TSRC} $< -o unittest $(LIBS)
else
	${CC} $(CFLAGS) ${TSRC} $< -o unittest $(LIBS) $(LFLAGS)
endif
	./unittest

gcov_report:
ifeq ($(OS), Darwin)
	$(CC) $(CFLAGS) $(GFLAGS) ${TSRC} ${SRC} -o test $(LIBS)
else
	$(CC) $(CFLAGS) $(GFLAGS) ${TSRC} ${SRC} -o test $(LIBS) $(LFLAGS)
endif
	./test
	lcov -t "stest" -o s21_test.info -c -d .
	genhtml -o report s21_test.info
	
valgrind: $(TARGET)
	$(CC) $(TFLAGS) ${TSRC} $< -o test $(LIBS) $(LFLAGS)
	CK_FORK=no valgrind --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all --verbose --log-file=valgrind.log ./unittest

cpp:
	@cppcheck --enable=all --std=c11 --inconclusive --suppress=missingIncludeSystem *.c

clang:
	cp ../materials/linters/.clang-format ../src/.clang-format
	clang-format -style=Google -n *.c *.h ./tests/*.c ./tests/*.h
	rm .clang-format

clean: 
	rm -rf *.a *.o *.out *.dSYM *.html *css *.gc* *.log
	rm -rf *test report *.info
 
rebuild: clean all
