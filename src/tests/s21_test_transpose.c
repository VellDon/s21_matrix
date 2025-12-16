#include "s21_matrix_test.h"

// Неуспешное транспонирование пустой матрицы
START_TEST(s21_transpose_test1) {
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(0, 0, &mtest), INCORRECT);
  ck_assert_int_eq(s21_transpose(&mtest, &mresult), INCORRECT);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest);
}
END_TEST

// Неуспешное транспонирование нулевой матрицы
START_TEST(s21_transpose_test2) {
  const int rows = 0;
  const int cols = 5;
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest), INCORRECT);
  ck_assert_int_eq(s21_transpose(&mtest, &mresult), INCORRECT);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное транспонирование квадратной матрицы
START_TEST(s21_transpose_test3) {
  const int size = 3;
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(size, size, &mtest), OK);
  // ck_assert_int_eq(s21_create_matrix(size, size, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(size, size, &mexpected), OK);
  int counter = 1;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      mtest.matrix[i][j] = counter++;
      mexpected.matrix[j][i] = mtest.matrix[i][j];
    }
  }
  ck_assert_int_eq(s21_transpose(&mtest, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mexpected, &mresult), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное транспонирование прямоугольной матрицы
START_TEST(s21_transpose_test4) {
  const int rows = 4;
  const int cols = 2;
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest), OK);
  // ck_assert_int_eq(s21_create_matrix(cols, rows, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(cols, rows, &mexpected), OK);
  int counter = 1;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mtest.matrix[i][j] = counter++;
      mexpected.matrix[j][i] = mtest.matrix[i][j];
    }
  }
  ck_assert_int_eq(s21_transpose(&mtest, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mexpected, &mresult), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное транспонирование случайной матрицы
START_TEST(s21_transpose_test5) {
  const int rows = rand() % 10 + 1;
  const int cols = rand() % 10 + 1;
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest), OK);
  // ck_assert_int_eq(s21_create_matrix(cols, rows, &mresult), OK);
  ck_assert_int_eq(s21_create_matrix(cols, rows, &mexpected), OK);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      double rand_val = s21_rnd(-10e10, 10e10);
      mtest.matrix[i][j] = rand_val;
      mexpected.matrix[j][i] = rand_val;
    }
  }
  ck_assert_int_eq(s21_transpose(&mtest, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mexpected, &mresult), SUCCESS);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest);
}
END_TEST

// Транспонирование с ошибкой - отрицательный размер
START_TEST(s21_transpose_test6) {
  int rows = rand() % 10 + 1;
  int cols = rand() % 10 + 1;
  rows = -rows;
  cols = -cols;
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest), INCORRECT);
  // ck_assert_int_eq(s21_create_matrix(cols, rows, &mresult), INCORRECT);
  ck_assert_int_eq(s21_transpose(&mtest, &mresult), INCORRECT);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest);
}
END_TEST

Suite *suite_transpose_matrix(void) {
  Suite *stest =
      suite_create("\033[0;32mMatrix Transpose (s21_transpose)\033[0m");
  TCase *tctest = tcase_create("Matrix Transpose");
  tcase_add_test(tctest, s21_transpose_test1);
  tcase_add_test(tctest, s21_transpose_test2);
  tcase_add_test(tctest, s21_transpose_test3);
  tcase_add_test(tctest, s21_transpose_test4);
  tcase_add_loop_test(tctest, s21_transpose_test5, 0, 10);
  tcase_add_loop_test(tctest, s21_transpose_test6, 0, 10);
  suite_add_tcase(stest, tctest);
  return stest;
}
