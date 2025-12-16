#include "s21_matrix_test.h"

// Успешное создание матрицы 3 x 3
START_TEST(s21_create_test1) {
  matrix_t mtest = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &mtest), OK);
  ck_assert_int_eq(mtest.rows, 3);
  ck_assert_int_eq(mtest.columns, 3);
  ck_assert_ptr_nonnull(mtest.matrix);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное создание матрицы с заполнением
START_TEST(s21_create_test2) {
  matrix_t mtest = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &mtest), OK);
  mtest.matrix[0][0] = 1.0;
  mtest.matrix[0][1] = 1.0;
  mtest.matrix[0][2] = 1.0;
  mtest.matrix[1][0] = 1.0;
  mtest.matrix[1][1] = 1.0;
  mtest.matrix[1][2] = 1.0;
  mtest.matrix[2][0] = 1.0;
  mtest.matrix[2][1] = 1.0;
  mtest.matrix[2][2] = 1.0;
  ck_assert_int_eq(mtest.rows, 3);
  ck_assert_int_eq(mtest.columns, 3);
  ck_assert_ptr_nonnull(mtest.matrix);
  for (int i = 0; i < mtest.rows; ++i) {
    for (int j = 0; j < mtest.columns; ++j) {
      ck_assert_double_eq(mtest.matrix[i][j], 1.0);
    }
  }
  s21_remove_matrix(&mtest);
}
END_TEST

// Создание с ошибкой столбцов
START_TEST(s21_create_test3) {
  const int rows = 0;
  const int cols = 10;
  matrix_t mtest = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest), INCORRECT);
  s21_remove_matrix(&mtest);
}
END_TEST

// Создание с ошибкой строк
START_TEST(s21_create_test4) {
  const int rows = 10;
  const int cols = 0;
  matrix_t mtest = {0};
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest), INCORRECT);
  s21_remove_matrix(&mtest);
}
END_TEST

// Создание с ошибкой - отрицательный размер
START_TEST(s21_create_test5) {
  matrix_t mtest = {0};
  int rows = rand() % 100 + 1;
  int cols = rand() % 100 + 1;
  rows = -rows;
  cols = -cols;
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest), INCORRECT);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное создание случайной матрицы
START_TEST(s21_create_test6) {
  const int rows = rand() % 100 + 1;
  const int cols = rand() % 100 + 1;
  matrix_t mtest = {0};
  s21_create_matrix(rows, cols, &mtest);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mtest.matrix[i][j] = 0;
      ck_assert_ldouble_eq_tol(0, mtest.matrix[i][j], 1e-07);
    }
  }
  ck_assert_int_eq(mtest.rows, rows);
  ck_assert_int_eq(mtest.columns, cols);
  s21_remove_matrix(&mtest);
}
END_TEST

Suite *suite_create_matrix(void) {
  Suite *stest =
      suite_create("\033[0;32mСreating matrices (s21_create_matrix)\033[0m");
  TCase *tctest = tcase_create("Сreating matrices");
  tcase_add_test(tctest, s21_create_test1);
  tcase_add_test(tctest, s21_create_test2);
  tcase_add_test(tctest, s21_create_test3);
  tcase_add_test(tctest, s21_create_test4);
  tcase_add_test(tctest, s21_create_test5);
  tcase_add_loop_test(tctest, s21_create_test6, 0, 10);
  suite_add_tcase(stest, tctest);
  return stest;
}