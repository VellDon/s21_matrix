#include "s21_matrix_test.h"

// Успешное вычитание нулевых матриц
START_TEST(s21_sub_test1) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &mtest2), OK);
  //  ck_assert_int_eq(s21_create_matrix(2, 2, &mresult), OK);
  for (int i = 0; i < mtest1.rows; i++) {
    for (int j = 0; j < mtest1.columns; j++) {
      mtest1.matrix[i][j] = 0.0;
      mtest2.matrix[i][j] = 0.0;
    }
  }
  ck_assert_int_eq(s21_sub_matrix(&mtest1, &mtest2, &mresult), OK);
  for (int i = 0; i < mresult.rows; i++) {
    for (int j = 0; j < mresult.columns; j++) {
      ck_assert_double_eq(mresult.matrix[i][j], 0.0);
    }
  }
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Успешное вычитание матриц с равными элементами
START_TEST(s21_sub_test2) {
  matrix_t mtest1;
  matrix_t mtest2;
  matrix_t mresult;
  matrix_t mexpected;

  // Создаем матрицы
  s21_create_matrix(2, 2, &mtest1);
  s21_create_matrix(2, 2, &mtest2);
  // s21_create_matrix(2, 2, &mresult);
  s21_create_matrix(2, 2, &mexpected);

  // Заполняем mtest1 и mtest2 значениями
  mtest1.matrix[0][0] = mtest2.matrix[0][0] = 1;
  mtest1.matrix[0][1] = mtest2.matrix[0][1] = 2;
  mtest1.matrix[1][0] = mtest2.matrix[1][0] = 3;
  mtest1.matrix[1][1] = mtest2.matrix[1][1] = 4;

  // Инициализируем mexpected нулями
  mexpected.matrix[0][0] = 0;
  mexpected.matrix[0][1] = 0;
  mexpected.matrix[1][0] = 0;
  mexpected.matrix[1][1] = 0;

  // Выполняем тест
  ck_assert_int_eq(s21_sub_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);

  // Освобождаем память
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Успешное вычитание "единичных" матриц
START_TEST(s21_sub_test3) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  s21_create_matrix(3, 3, &mtest1);
  s21_create_matrix(3, 3, &mtest2);
  //  s21_create_matrix(3, 3, &mresult);
  s21_create_matrix(3, 3, &mexpected);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      mtest1.matrix[i][j] = mtest2.matrix[i][j] = (i == j ? 1 : 0);
      mexpected.matrix[i][j] = 0;
    }
  }
  ck_assert_int_eq(s21_sub_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Успешное вычитание случайно сгенерированных 2-х матриц
START_TEST(s21_sub_test4) {
  int rows = rand() % 100 + 1;
  int cols = rand() % 100 + 1;
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  matrix_t mexpected = {0};
  s21_create_matrix(rows, cols, &mtest1);
  s21_create_matrix(rows, cols, &mtest2);
  //  s21_create_matrix(rows, cols, &mresult);
  s21_create_matrix(rows, cols, &mexpected);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mtest1.matrix[i][j] = s21_rnd(DBL_MIN, DBL_MAX);
      mtest2.matrix[i][j] = s21_rnd(DBL_MIN, DBL_MAX);
      mexpected.matrix[i][j] = mtest1.matrix[i][j] - mtest2.matrix[i][j];
    }
  }
  ck_assert_int_eq(s21_sub_matrix(&mtest1, &mtest2, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

// Неуспешное вычитание случайно сгенерированных 2-х матриц разных размеров
START_TEST(s21_sub_test5) {
  matrix_t mtest1 = {0};
  matrix_t mtest2 = {0};
  matrix_t mresult = {0};
  const int rows = rand() % 100 + 1;
  const int cols = rand() % 100 + 1;
  const int rows1 = rand() % 100 + 1;
  const int cols1 = rand() % 100 + 1;
  ck_assert_int_eq(s21_create_matrix(rows, cols, &mtest1), OK);
  ck_assert_int_eq(s21_create_matrix(rows1, cols1, &mtest2), OK);
  // ck_assert_int_eq(s21_create_matrix(rows, cols, &mresult), OK);
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      mtest1.matrix[i][j] = s21_rnd(DBL_MIN, DBL_MAX) + 1;
    }
  }
  for (int i = 0; i < rows1; i++) {
    for (int j = 0; j < cols1; j++) {
      mtest2.matrix[i][j] = s21_rnd(DBL_MIN, DBL_MAX);
    }
  }
  ck_assert_int_eq(s21_sub_matrix(&mtest1, &mtest2, &mresult), ERROR);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest2);
  s21_remove_matrix(&mtest1);
}
END_TEST

Suite *suite_sub_matrix(void) {
  Suite *stest = suite_create(
      "\033[0;32mSubtracting two matrices (s21_sub_matrix)\033[0m");
  TCase *tctest = tcase_create("Subtracting two matrices");
  tcase_add_test(tctest, s21_sub_test1);
  tcase_add_test(tctest, s21_sub_test2);
  tcase_add_test(tctest, s21_sub_test3);
  tcase_add_loop_test(tctest, s21_sub_test4, 0, 10);
  tcase_add_loop_test(tctest, s21_sub_test5, 0, 10);
  suite_add_tcase(stest, tctest);
  return stest;
}
