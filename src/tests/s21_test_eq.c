#include "s21_matrix_test.h"

// Успешное сравнение нулевых матриц
START_TEST(s21_eq_test1) {
  matrix_t mtest1;
  matrix_t mtest2;

  // Создание матриц (инициализация происходит внутри этих функций)
  s21_create_matrix(2, 2, &mtest1);
  s21_create_matrix(2, 2, &mtest2);
  mtest1.matrix[0][0] = mtest2.matrix[0][0] = 0;
  mtest1.matrix[0][1] = mtest2.matrix[0][1] = 0;
  mtest1.matrix[1][0] = mtest2.matrix[1][0] = 0;
  mtest1.matrix[1][1] = mtest2.matrix[1][1] = 0;

  // Проверка на равенство матриц
  ck_assert_int_eq(s21_eq_matrix(&mtest1, &mtest2), SUCCESS);

  // Удаление матриц
  s21_remove_matrix(&mtest1);
  s21_remove_matrix(&mtest2);
}
END_TEST

// Успешное сравнение идентичных матриц
START_TEST(s21_eq_test2) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  s21_create_matrix(3, 3, &mtest1);
  s21_create_matrix(3, 3, &mtest2);
  mtest1.matrix[0][0] = mtest2.matrix[0][0] = 1;
  mtest1.matrix[0][1] = mtest2.matrix[0][1] = 2;
  mtest1.matrix[0][2] = mtest2.matrix[0][2] = 3;
  mtest1.matrix[1][0] = mtest2.matrix[1][0] = 5;
  mtest1.matrix[1][1] = mtest2.matrix[1][1] = 6;
  mtest1.matrix[1][2] = mtest2.matrix[1][2] = 7;
  mtest1.matrix[2][0] = mtest2.matrix[2][0] = 8;
  mtest1.matrix[2][1] = mtest2.matrix[2][1] = 9;
  mtest1.matrix[2][2] = mtest2.matrix[2][2] = 0;
  ck_assert_int_eq(s21_eq_matrix(&mtest1, &mtest2), SUCCESS);
  s21_remove_matrix(&mtest1);
  s21_remove_matrix(&mtest2);
}
END_TEST

// Успешное сравнение матриц с разницей в 1e-7
START_TEST(s21_eq_test3) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  s21_create_matrix(5, 5, &mtest1);
  s21_create_matrix(5, 5, &mtest2);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      mtest1.matrix[i][j] = 1.234567890;
      mtest2.matrix[i][j] = 1.234567899;
    }
  }
  ck_assert_int_eq(s21_eq_matrix(&mtest1, &mtest2), SUCCESS);
  s21_remove_matrix(&mtest1);
  s21_remove_matrix(&mtest2);
}
END_TEST

// Неуспешное сравнение матриц с разницей более 1e-7
START_TEST(s21_eq_test4) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  s21_create_matrix(5, 5, &mtest1);
  s21_create_matrix(5, 5, &mtest2);
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      mtest1.matrix[i][j] = 1.234567;
      mtest2.matrix[i][j] = 1.234567 + 0.0000001;
    }
  }
  ck_assert_int_eq(s21_eq_matrix(&mtest1, &mtest2), FAILURE);
  s21_remove_matrix(&mtest1);
  s21_remove_matrix(&mtest2);
}
END_TEST

// Неуспешное сравнение матриц разного размера
START_TEST(s21_eq_test5) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  s21_create_matrix(3, 3, &mtest1);
  s21_create_matrix(3, 4, &mtest2);
  ck_assert_int_eq(s21_eq_matrix(&mtest1, &mtest2), FAILURE);
  s21_remove_matrix(&mtest1);
  s21_remove_matrix(&mtest2);
}

// Успешное сравнение равных матриц со случайным значением
START_TEST(s21_eq_test6) {
  const int rows = rand() % 100 + 1;
  const int cols = rand() % 100 + 1;
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  s21_create_matrix(rows, cols, &mtest1);
  s21_create_matrix(rows, cols, &mtest2);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      double rand_val = s21_rnd(DBL_MIN, DBL_MAX);
      mtest1.matrix[i][j] = rand_val;
      mtest2.matrix[i][j] = rand_val;
    }
  }
  ck_assert_int_eq(s21_eq_matrix(&mtest1, &mtest2), SUCCESS);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Неуспешное сравнение случайных матриц
START_TEST(s21_eq_test7) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  const int rows1 = rand() % 100 + 1;
  const int cols1 = rand() % 100 + 1;
  const int rows2 = rand() % 100 + 1;
  const int cols2 = rand() % 100 + 1;
  ck_assert_int_eq(s21_create_matrix(rows1, cols1, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(rows2, cols2, &mtest2), OK);
  for (int i = 0; i < rows1; i++) {
    for (int j = 0; j < cols1; j++) {
      double rand_val1 = s21_rnd(DBL_MIN, DBL_MAX);
      mtest1.matrix[i][j] = rand_val1;
    }
  }
  for (int i = 0; i < rows2; i++) {
    for (int j = 0; j < cols2; j++) {
      double rand_val2 = s21_rnd(DBL_MIN, DBL_MAX);
      mtest2.matrix[i][j] = rand_val2;
    }
  }
  ck_assert_int_eq(s21_eq_matrix(&mtest1, &mtest2), FAILURE);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Неуспешное сравнение неравных матриц по размерности
START_TEST(s21_eq_test8) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  int rows = rand() % 100 + 1;
  int cols = rand() % 100 + 1;
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(rows + 1, cols + 1, &mtest2), OK);
  ck_assert_int_eq(s21_eq_matrix(&mtest1, &mtest2), FAILURE);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

Suite *suite_eq_matrix(void) {
  Suite *stest = suite_create(
      "\033[0;32mСomparison of two matrices (s21_eq_matrix)\033[0m");
  TCase *tctest = tcase_create("Сomparison of two matrices");
  tcase_add_test(tctest, s21_eq_test1);
  tcase_add_test(tctest, s21_eq_test2);
  tcase_add_test(tctest, s21_eq_test3);
  tcase_add_test(tctest, s21_eq_test4);
  tcase_add_test(tctest, s21_eq_test5);
  tcase_add_loop_test(tctest, s21_eq_test6, 0, 10);
  tcase_add_loop_test(tctest, s21_eq_test7, 0, 10);
  tcase_add_loop_test(tctest, s21_eq_test8, 0, 10);
  suite_add_tcase(stest, tctest);
  return stest;
}
