#include "s21_matrix.h"
// Функция для создания матрицы
int s21_create_matrix(int rows, int columns, matrix_t *result) {
  if (rows <= 0 || columns <= 0) {
    return INCORRECT;  // Некорректные параметры для матрицы
  }

  // Выделение памяти для массива указателей на строки
  result->matrix = (double **)malloc(rows * sizeof(double *));
  if (result->matrix == NULL) {
    return ERROR;  // Ошибка выделения памяти
  }

  result->rows = rows;
  result->columns = columns;

  // для каждой строки
  for (int i = 0; i < rows; i++) {
    result->matrix[i] = (double *)malloc(columns * sizeof(double));
    if (result->matrix[i] == NULL) {
      // освободим уже выделенную память
      for (int j = 0; j < i; j++) {
        free(result->matrix[j]);
      }
      free(result->matrix);
      return ERROR;  // Ошибка выделения памяти
    }
  }

  return OK;
}
// Функция для освобождения памяти, занятой матрицей
void s21_remove_matrix(matrix_t *A) {
  if (A == NULL || A->matrix == NULL) {
    return;  // Если матрица не инициализирована, ничего не делаем
  }

  // Освобождение памяти для каждой строки матрицы
  for (int i = 0; i < A->rows; i++) {
    free(A->matrix[i]);  // Освобождаем память, выделенную для строки
  }

  // Освобождение памяти для самого массива указателей на строки
  free(A->matrix);  // Освобождаем память, выделенную для массива указателей

  // Обнуляем указатели, чтобы предотвратить доступ к уже освобожденной памяти
  A->matrix = NULL;
  A->rows = 0;
  A->columns = 0;
}
// Функция для умножения двух матриц
int s21_mult_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_is_valid_matrix(A) != 0 || s21_is_valid_matrix(B) != 0 ||
      result == NULL) {
    return INCORRECT;
  }
  if (A->columns != B->rows) {
    return ERROR;
  }
  // Создание новой матрицы result с размером A->rows x B->columns
  if (s21_create_matrix(A->rows, B->columns, result) !=
      OK) {  // Если не удалось, возвращаем код ошибки
    return INCORRECT;
  }
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < B->columns; j++) {
      result->matrix[i][j] = 0;  // Инициализация элемента
      for (int k = 0; k < A->columns; k++) {
        result->matrix[i][j] += A->matrix[i][k] * B->matrix[k][j];
      }
    }
  }
  return OK;
}
// умножение на число
int s21_mult_number(matrix_t *A, double number, matrix_t *result) {
  if (s21_is_valid_matrix(A) != 0)
    return INCORRECT;  // Проверка входной матрицы
  if (s21_create_matrix(A->rows, A->columns, result) != 0) {
    return INCORRECT;
  }
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] * number;
    }
  }

  return OK;
}
// вычитание
int s21_sub_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_is_valid_matrix(A) != 0 || s21_is_valid_matrix(B) != 0 ||
      result == NULL) {
    return INCORRECT;  // одна из матриц не инициализирована
  }
  if (A->rows != B->rows || A->columns != B->columns) {
    return ERROR;  // Матрицы разного размера
  }
  if (s21_create_matrix(A->rows, A->columns, result) != 0) {
    return INCORRECT;
  }
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] - B->matrix[i][j];
    }
  }

  return OK;
}
// сложение
int s21_sum_matrix(matrix_t *A, matrix_t *B, matrix_t *result) {
  if (s21_is_valid_matrix(A) != 0 || s21_is_valid_matrix(B) != 0 ||
      result == NULL) {
    return INCORRECT;
  }
  if (A->rows != B->rows || A->columns != B->columns) {
    return ERROR;  // Матрицы разного размера
  }
  if (s21_create_matrix(A->rows, A->columns, result) != OK) {
    return INCORRECT;
  }
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[i][j] = A->matrix[i][j] + B->matrix[i][j];
    }
  }

  return OK;
}
// Функция для транспонирования матрицы
int s21_transpose(matrix_t *A, matrix_t *result) {
  if (s21_is_valid_matrix(A) != OK) {
    return INCORRECT;  // Общая проверка на NULL и пустую матрицу
  }
  int status = s21_create_matrix(A->columns, A->rows, result);
  if (status) {
    return ERROR;
  }
  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      result->matrix[j][i] = A->matrix[i][j];
    }
  }
  return OK;
}
// Проверяет является ли матрица пустой
int s21_is_valid_matrix(matrix_t *matrixA) {
  if (matrixA == NULL || matrixA->matrix == NULL || matrixA->rows <= 0 ||
      matrixA->columns <= 0) {
    return INCORRECT;
  }
  return 0;
}
int s21_eq_matrix(matrix_t *A, matrix_t *B) {
  if (!A || !B || !A->matrix || !B->matrix || A->columns != B->columns ||
      A->rows != B->rows) {
    return FAILURE;
  }

  for (int i = 0; i < A->rows; i++) {
    for (int j = 0; j < A->columns; j++) {
      if (fabs(A->matrix[i][j] - B->matrix[i][j]) > 1e-7) {
        return FAILURE;
      }
    }
  }

  return SUCCESS;
}
// алгебраич - дополнения
int s21_calc_complements(matrix_t *A, matrix_t *result) {
  int flag = OK;

  if (A->matrix == NULL || result == NULL) {
    flag = INCORRECT;
  } else if (s21_create_matrix(A->rows, A->columns, result) != OK) {
    flag = INCORRECT;
  } else if (A->rows != A->columns) {
    flag = ERROR;
  } else {
    for (int i = 0; i < A->rows; i++) {
      for (int j = 0; j < A->columns; j++) {
        result->matrix[i][j] = s21_minor(A, i, j) * pow(-1, i + j);
      }
    }
  }

  return flag;
}
// минор матрицы
double s21_minor(matrix_t *A, int row, int col) {
  matrix_t minor_matrix = {0};

  s21_create_matrix(A->rows - 1, A->columns - 1, &minor_matrix);
  int m_i = 0, m_j = 0;
  for (int i = 0; i < A->rows; i++) {
    if (i != row) {
      for (int j = 0; j < A->columns; j++) {
        if (j != col) {
          minor_matrix.matrix[m_i][m_j] = A->matrix[i][j];
          m_j++;
        }
      }
      m_i++;
      m_j = 0;
    }
  }

  double minor_determinant = 0;
  s21_determinant(&minor_matrix, &minor_determinant);
  s21_remove_matrix(&minor_matrix);

  return minor_determinant;
}
// детерминант
int s21_determinant(matrix_t *A, double *result) {
  int flag = OK;

  if (A->matrix == NULL || result == NULL) {
    flag = INCORRECT;
  } else if (A->rows != A->columns) {
    flag = ERROR;
  }

  if (A->rows == 1 && flag == OK) {
    *result = A->matrix[0][0];
  } else if (A->rows == 2 && flag == OK) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
  } else {
    double determinant = 0;
    for (int i = 0; i < A->columns; i++) {
      determinant +=
          (i % 2 == 0 ? 1 : -1) * A->matrix[0][i] * s21_minor(A, 0, i);
    }
    *result = determinant;
  }

  return flag;
}
// обратная матрица
int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  int flag = OK;
  double res = 0.0;

  if (A == NULL || result == NULL || A->matrix == NULL) {
    flag = INCORRECT;
  } else if (A->rows != A->columns) {
    flag = ERROR;
  } else if (s21_determinant(A, &res) != OK || res == 0.0) {
    flag = ERROR;
  } else if (s21_create_matrix(A->rows, A->columns, result) != OK) {
    flag = INCORRECT;
  } else {
    matrix_t calc_result = {0};
    matrix_t transpose_result = {0};

    if (s21_calc_complements(A, &calc_result) != OK) {
      flag = INCORRECT;
    } else if (s21_transpose(&calc_result, &transpose_result) != OK) {
      flag = INCORRECT;
    } else {
      for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < A->columns; j++) {
          result->matrix[i][j] = transpose_result.matrix[i][j] / res;
        }
      }
    }
    s21_remove_matrix(&calc_result);
    s21_remove_matrix(&transpose_result);
  }
  return flag;
}

/*
int s21_inverse_matrix(matrix_t *A, matrix_t *result) {
  // Проверка, является ли матрица квадратной
  if (A->rows != A->columns) {
    return INCORRECT;  // Ошибка: матрица не квадратная
  }
  if (A->matrix == NULL) {
    return INCORRECT;
  }
  // Вычисление определителя
  double det_A = 0;
  s21_determinant(A, &det_A);
  if (det_A == 0) {
    return ERROR;  // Ошибка: обратная матрица не существует
  }
  // Инициализация матрицы результата
  if (s21_create_matrix(A->rows, A->columns, result) != 0) {
    return ERROR;  // Ошибка: не удалось создать матрицу результата
  }
  // Вычисление алгебраических дополнений
  matrix_t complements = {0};
  if (s21_create_matrix(A->rows, A->columns, &complements) != 0) {
    s21_remove_matrix(result);
    return ERROR;  // Ошибка: не удалось создать матрицу для алгебраических
                   // дополнений
  }
  // Вычисление матрицы алгебраических дополнений
  if (s21_calc_complements(A, &complements) != 0) {
    s21_remove_matrix(result);
    s21_remove_matrix(&complements);
    return ERROR;  // Ошибка при вычислении матрицы дополнений
  }
  // Транспонирование матрицы дополнений для получения присоединенной матрицы
  matrix_t adjugate;
  if (s21_create_matrix(A->rows, A->columns, &adjugate) != 0) {
    s21_remove_matrix(result);
    s21_remove_matrix(&complements);
    return ERROR;  // Ошибка: не удалось создать присоединенную матрицу
  }
  s21_transpose(&complements, &adjugate);
  s21_remove_matrix(&complements);  // Очистка ненужной матрицы дополнений

  // Делим каждый элемент присоединенной матрицы на определитель, чтобы получить
  // обратную матрицу
  for (int i = 0; i < result->rows; i++) {
    for (int j = 0; j < result->columns; j++) {
      result->matrix[i][j] = adjugate.matrix[i][j] / det_A;
    }
  }

  s21_remove_matrix(&adjugate);  // Очистка присоединенной матрицы
  return OK;                     // Успех
}
int s21_determinant(matrix_t *A, double *result) {
  if (s21_is_valid_matrix(A) != 0 || result == NULL)
    return INCORRECT;  // Проверка входной матрицы
  // Проверка, что матрица квадратная
  if (A->rows != A->columns) {
    return ERROR;  // Если матрица не квадратная, определитель не существует
  }

  // Базовые случаи
  if (A->rows == 1) {
    *result = A->matrix[0][0];
    return OK;
  } else if (A->rows == 2) {
    *result =
        A->matrix[0][0] * A->matrix[1][1] - A->matrix[0][1] * A->matrix[1][0];
    return OK;
  } else {
    double det = 0;
    matrix_t minor = {0};
    // Рекурсивный случай: разложение по первой строке
    for (int j = 0; j < A->columns; j++) {
      // Создаем минор для элемента A[0][j]
      if(s21_create_matrix(A->rows - 1, A->columns - 1, &minor) != 0){
        return ERROR;
      }
      for (int row = 1; row < A->rows; row++) {
        int col_minor = 0;  // Индекс для столбца в миноре
        for (int col = 0; col < A->columns; col++) {
          if (col == j) continue;  // Пропускаем столбец j
          minor.matrix[row - 1][col_minor] = A->matrix[row][col];
          col_minor++;
        }
      }

      // Условие Лапласа: знак зависит от позиции
      double minor_det = 0;
      s21_determinant(&minor, &minor_det);
      det += (j % 2 == 0 ? 1 : -1) * A->matrix[0][j] * minor_det;

      // Освобождаем память, выделенную для минора
      s21_remove_matrix(&minor);
    }

    *result = det;
    return OK;
  }
}
int s21_calc_complements(matrix_t *A, matrix_t *result) {
  if (s21_is_valid_matrix(A) != 0 || result == NULL)
    return INCORRECT;  // Проверка входной матрицы
  if (A->columns != A->rows) {
    return ERROR;
  }
  if(s21_create_matrix(A->rows, A->columns, result) != OK){
    return INCORRECT;
  }
  int i = 0, j = 0;
  for (i = 0; i < A->rows; i++) {
    for (j = 0; j < A->columns; j++) {
      matrix_t Minors = {0};
      s21_create_matrix(A->rows - 1, A->columns - 1, &Minors);
      s21_cut(i, j, A, &Minors);
      double mi_matrix = 0.0;
      s21_determinant(&Minors, &mi_matrix);
      result->matrix[i][j] = (i + j) % 2 == 0 ? mi_matrix : -mi_matrix;
      s21_remove_matrix(&Minors);
    }
  }
  return OK;
}
// вырезание минора
int s21_cut(int i, int j, matrix_t *A, matrix_t *result) {
  int a = 0, b = 0;

  for (int k = 0; k < A->rows; k++) {
    if (k == i) continue;  // Пропускаем строку i
    b = 0;  // Обнуляем b при переходе на новую строку

    for (int z = 0; z < A->columns; z++) {
      if (z == j) continue;  // Пропускаем столбец j

      // Записываем элемент в минорную матрицу
      result->matrix[a][b] = A->matrix[k][z];
      b++;
    }
    a++;
  }
  return OK;
}*/