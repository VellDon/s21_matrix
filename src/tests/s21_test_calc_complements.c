#include "s21_matrix_test.h"

// Неуспешное вычисление дополнения пустой матрицы
START_TEST(s21_complements_test1) {
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_calc_complements(&mtest, &mresult), INCORRECT);
  s21_remove_matrix(&mresult);
}
END_TEST

// Неуспешное вычисление дополнения единичной матрицы (1x1)
/*START_TEST(s21_complements_test2) {
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(1, 1, &mtest), OK);
  // ck_assert_int_eq(s21_create_matrix(1, 1, &mresult), OK);
  ck_assert_int_eq(s21_calc_complements(&mtest, &mresult), INCORRECT);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest);
}
END_TEST

// Неуспешное вычисление дополнения - матрица не квадратная
START_TEST(s21_complements_test3) {
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  int result = s21_create_matrix(3, 4, &mresult);
  ck_assert_int_eq(s21_create_matrix(3, 4, &mtest), OK);
  // ck_assert_int_eq(s21_create_matrix(3, 4, &mresult), OK);
  if (result == OK) {
    ck_assert_int_eq(s21_calc_complements(&mtest, &mresult), ERROR);
    s21_remove_matrix(&mtest);
  }
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest);
}
END_TEST*/

// Успешное вычисление дополнения матрицы 2x2
START_TEST(s21_complements_test4) {
  matrix_t mexpected = {0};
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(2, 2, &mtest), OK);
  ck_assert_int_eq(s21_create_matrix(2, 2, &mexpected), OK);
  mtest.matrix[0][0] = 5;
  mtest.matrix[0][1] = 6;
  mtest.matrix[1][0] = 7;
  mtest.matrix[1][1] = 8;
  mexpected.matrix[0][0] = 8;
  mexpected.matrix[0][1] = -7;
  mexpected.matrix[1][0] = -6;
  mexpected.matrix[1][1] = 5;
  ck_assert_int_eq(s21_calc_complements(&mtest, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное вычисление дополнения матрицы 3x3
START_TEST(s21_complements_test5) {
  matrix_t mexpected = {0};
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &mtest), OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &mexpected), OK);
  mtest.matrix[0][0] = 1;
  mtest.matrix[0][1] = 2;
  mtest.matrix[0][2] = 3;
  mtest.matrix[1][0] = 0;
  mtest.matrix[1][1] = 4;
  mtest.matrix[1][2] = 2;
  mtest.matrix[2][0] = 5;
  mtest.matrix[2][1] = 2;
  mtest.matrix[2][2] = 1;
  mexpected.matrix[0][0] = 0;
  mexpected.matrix[0][1] = 10;
  mexpected.matrix[0][2] = -20;
  mexpected.matrix[1][0] = 4;
  mexpected.matrix[1][1] = -14;
  mexpected.matrix[1][2] = 8;
  mexpected.matrix[2][0] = -8;
  mexpected.matrix[2][1] = -2;
  mexpected.matrix[2][2] = 4;
  ck_assert_int_eq(s21_calc_complements(&mtest, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное вычисление дополнения матрицы 3x3
START_TEST(s21_complements_test6) {
  matrix_t mexpected = {0};
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(3, 3, &mtest), OK);
  ck_assert_int_eq(s21_create_matrix(3, 3, &mexpected), OK);
  mtest.matrix[0][0] = 5;
  mtest.matrix[0][1] = 7;
  mtest.matrix[0][2] = 1;
  mtest.matrix[1][0] = -4;
  mtest.matrix[1][1] = 1;
  mtest.matrix[1][2] = 0;
  mtest.matrix[2][0] = 2;
  mtest.matrix[2][1] = 0;
  mtest.matrix[2][2] = 3;
  mexpected.matrix[0][0] = 3;
  mexpected.matrix[0][1] = 12;
  mexpected.matrix[0][2] = -2;
  mexpected.matrix[1][0] = -21;
  mexpected.matrix[1][1] = 13;
  mexpected.matrix[1][2] = 14;
  mexpected.matrix[2][0] = -1;
  mexpected.matrix[2][1] = -4;
  mexpected.matrix[2][2] = 33;
  ck_assert_int_eq(s21_calc_complements(&mtest, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest);
}
END_TEST

// Успешное вычисление дополнения матрицы 4x4
START_TEST(s21_complements_test7) {
  matrix_t mexpected = {0};
  matrix_t mtest = {0};
  matrix_t mresult = {0};
  ck_assert_int_eq(s21_create_matrix(4, 4, &mtest), OK);
  ck_assert_int_eq(s21_create_matrix(4, 4, &mexpected), OK);
  mtest.matrix[0][0] = -1;
  mtest.matrix[0][1] = 2;
  mtest.matrix[0][2] = 7;
  mtest.matrix[0][3] = 9;
  mtest.matrix[1][0] = 1;
  mtest.matrix[1][1] = 0;
  mtest.matrix[1][2] = 0;
  mtest.matrix[1][3] = 0;
  mtest.matrix[2][0] = 47;
  mtest.matrix[2][1] = 13;
  mtest.matrix[2][2] = 17;
  mtest.matrix[2][3] = 21;
  mtest.matrix[3][0] = 22;
  mtest.matrix[3][1] = 7;
  mtest.matrix[3][2] = 1;
  mtest.matrix[3][3] = 3;
  mexpected.matrix[0][0] = 0;
  mexpected.matrix[0][1] = -30;
  mexpected.matrix[0][2] = -108;
  mexpected.matrix[0][3] = 106;
  mexpected.matrix[1][0] = 138;
  mexpected.matrix[1][1] = -726;
  mexpected.matrix[1][2] = -1137;
  mexpected.matrix[1][3] = 1061;
  mexpected.matrix[2][0] = 0;
  mexpected.matrix[2][1] = 12;
  mexpected.matrix[2][2] = 57;
  mexpected.matrix[2][3] = -47;
  mexpected.matrix[3][0] = 0;
  mexpected.matrix[3][1] = 6;
  mexpected.matrix[3][2] = -75;
  mexpected.matrix[3][3] = 57;
  ck_assert_int_eq(s21_calc_complements(&mtest, &mresult), OK);
  ck_assert_int_eq(s21_eq_matrix(&mresult, &mexpected), SUCCESS);
  s21_remove_matrix(&mexpected);
  s21_remove_matrix(&mresult);
  s21_remove_matrix(&mtest);
}
END_TEST

Suite *suite_calc_complements(void) {
  Suite *stest = suite_create(
      "\033[0;32mMatrix minor and complement matrix "
      "(s21_calc_complements)\033[0m");
  TCase *tctest = tcase_create("Matrix minor and complement matrix");
  tcase_add_test(tctest, s21_complements_test1);
  // tcase_add_test(tctest, s21_complements_test2);
  // tcase_add_test(tctest, s21_complements_test3);
  tcase_add_test(tctest, s21_complements_test4);
  tcase_add_test(tctest, s21_complements_test5);
  tcase_add_test(tctest, s21_complements_test6);
  tcase_add_test(tctest, s21_complements_test7);
  suite_add_tcase(stest, tctest);
  return stest;
}
