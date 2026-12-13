#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>

#define SIZE 7

int task1();
int task2();
void put_table(int rows, int cols, double a[][cols]);
double min_in_row(int cols, double a[][cols], int row);
double max_in_col(int rows, int cols, double a[][cols], int col);
int find_diag(int n, int cols, double a[][cols], double value);
void full_matrix(int m[][SIZE]);
void put_matrix(int m[][SIZE]);
void transpose(int m[][SIZE], int t[][SIZE]);
int sum_col_over(int m[][SIZE], int col, int limit);
int sum_row_under(int m[][SIZE], int row, int limit);
int count_nonzero_row(int m[][SIZE], int row);
int count_col_less(int m[][SIZE], int col, int limit);
int sum_even_col(int m[][SIZE], int col);
int count_even_col(int m[][SIZE], int col);
int sum_div_row(int m[][SIZE], int row, int d);
int count_div_row(int m[][SIZE], int row, int d);
int sum_neg_row(int m[][SIZE], int row);
int pairs_in_rows(int m[][SIZE]);
int pairs_in_cols(int m[][SIZE]);
int max_row(int m[][SIZE]);
int max_col(int m[][SIZE]);

int main() {
    setlocale(LC_CTYPE, "RUS");
    task1();
    task2();
    return 0;
}

// Вариант 3
int task1() {
    int rows, cols, row, col, k, n;
    double value;

    printf("Введите число строк и столбцов > ");
    scanf("%d %d", &rows, &cols);
    if (rows < 1 || cols < 1) {
        printf("Размеры должны быть не меньше 1\n");
        return 0;
    }

    double a[rows][cols];

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            double f = j;
            while (f >= 1)
                f = f / 10;
            a[i][j] = i + f;
        }

    put_table(rows, cols, a);

    printf("Элемент в правом нижнем углу: %.2f\n", a[rows - 1][cols - 1]);

    printf("Введите номер строки (от 0 до %d) > ", rows - 1);
    scanf("%d", &row);
    if (row < 0 || row >= rows) {
        printf("Неверный номер строки\n");
        return 0;
    }
    printf("Минимум в строке %d: %.2f\n", row, min_in_row(cols, a, row));

    printf("Введите номер столбца (от 0 до %d) > ", cols - 1);
    scanf("%d", &col);
    if (col < 0 || col >= cols) {
        printf("Неверный номер столбца\n");
        return 0;
    }
    printf("Максимум в столбце %d: %.2f\n", col, max_in_col(rows, cols, a, col));

    printf("Введите значение для поиска на главной диагонали > ");
    scanf("%lf", &value);
    n = rows;
    if (cols < rows)
        n = cols;
    k = find_diag(n, cols, a, value);
    if (k == -1)
        printf("не найден\n");
    else
        printf("Найден на позиции [%d][%d]\n", k, k);

    return 0;
}

int task2() {
    int m[SIZE][SIZE], t[SIZE][SIZE];
    int row, col, cnt;

    full_matrix(m);
    transpose(m, t);
    printf("\nИсходный массив:\n");
    put_matrix(m);
    printf("Транспонированный массив:\n");
    put_matrix(t);

    printf("Сумма элементов 2 столбца, больших 10: %d\n", sum_col_over(m, 1, 10));
    printf("Сумма элементов 3 строки, не больших 25: %d\n", sum_row_under(m, 2, 25));
    printf("Количество ненулевых элементов 1 строки: %d\n", count_nonzero_row(m, 0));
    printf("Количество элементов 2 столбца меньше -5: %d\n", count_col_less(m, 1, -5));

    cnt = count_even_col(m, 2);
    if (cnt == 0)
        printf("Среднее чётных элементов 3 столбца: нет чётных\n");
    else
        printf("Среднее чётных элементов 3 столбца: %.2f\n", (double)sum_even_col(m, 2) / cnt);

    cnt = count_div_row(m, 3, 3);
    if (cnt == 0)
        printf("Среднее элементов 4 строки, кратных 3: таких нет\n");
    else
        printf("Среднее элементов 4 строки, кратных 3: %.2f\n", (double)sum_div_row(m, 3, 3) / cnt);

    printf("Сумма отрицательных элементов 5 строки: %d\n", sum_neg_row(m, 4));

    printf("Пар равных соседних элементов в строках: %d\n", pairs_in_rows(m));
    printf("Пар равных соседних элементов в столбцах: %d\n", pairs_in_cols(m));
    printf("Всего пар: %d\n", pairs_in_rows(m) + pairs_in_cols(m));

    row = max_row(m);
    col = max_col(m);
    printf("Максимум %d: строка %d, столбец %d\n", m[row][col], row + 1, col + 1);

    return 0;
}

void put_table(int rows, int cols, double a[rows][cols]) {
    printf("      ");
    for (int j = 0; j < cols; j++)
        printf("%6d", j);
    printf("\n");
    for (int i = 0; i < rows; i++) {
        printf("%6d", i);
        for (int j = 0; j < cols; j++)
            printf("%6.2f", a[i][j]);
        printf("\n");
    }
}

double min_in_row(int cols, double a[][cols], int row) {
    double min = a[row][0];
    for (int j = 1; j < cols; j++)
        if (a[row][j] < min)
            min = a[row][j];
    return min;
}

double max_in_col(int rows, int cols, double a[][cols], int col) {
    double max = a[0][col];
    for (int i = 1; i < rows; i++)
        if (a[i][col] > max)
            max = a[i][col];
    return max;
}

int find_diag(int n, int cols, double a[][cols], double value) {
    for (int i = 0; i < n; i++)
        if (a[i][i] == value)
            return i;
    return -1;
}

void full_matrix(int m[][SIZE]) {
    int k = -10;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++) {
            m[i][j] = k;
            k++;
            if (k > 10)
                k = -10;
        }
}

void put_matrix(int m[][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++)
            printf("%4d", m[i][j]);
        printf("\n");
    }
}

void transpose(int m[][SIZE], int t[][SIZE]) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            t[j][i] = m[i][j];
}

int sum_col_over(int m[][SIZE], int col, int limit) {
    int sum = 0;
    for (int i = 0; i < SIZE; i++)
        if (m[i][col] > limit)
            sum += m[i][col];
    return sum;
}

int sum_row_under(int m[][SIZE], int row, int limit) {
    int sum = 0;
    for (int j = 0; j < SIZE; j++)
        if (m[row][j] <= limit)
            sum += m[row][j];
    return sum;
}

int count_nonzero_row(int m[][SIZE], int row) {
    int cnt = 0;
    for (int j = 0; j < SIZE; j++)
        if (m[row][j] != 0)
            cnt++;
    return cnt;
}

int count_col_less(int m[][SIZE], int col, int limit) {
    int cnt = 0;
    for (int i = 0; i < SIZE; i++)
        if (m[i][col] < limit)
            cnt++;
    return cnt;
}

int sum_even_col(int m[][SIZE], int col) {
    int sum = 0;
    for (int i = 0; i < SIZE; i++)
        if (m[i][col] % 2 == 0)
            sum += m[i][col];
    return sum;
}

int count_even_col(int m[][SIZE], int col) {
    int cnt = 0;
    for (int i = 0; i < SIZE; i++)
        if (m[i][col] % 2 == 0)
            cnt++;
    return cnt;
}

int sum_div_row(int m[][SIZE], int row, int d) {
    int sum = 0;
    for (int j = 0; j < SIZE; j++)
        if (m[row][j] % d == 0)
            sum += m[row][j];
    return sum;
}

int count_div_row(int m[][SIZE], int row, int d) {
    int cnt = 0;
    for (int j = 0; j < SIZE; j++)
        if (m[row][j] % d == 0)
            cnt++;
    return cnt;
}

int sum_neg_row(int m[][SIZE], int row) {
    int sum = 0;
    for (int j = 0; j < SIZE; j++)
        if (m[row][j] < 0)
            sum += m[row][j];
    return sum;
}

int pairs_in_rows(int m[][SIZE]) {
    int cnt = 0;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE - 1; j++)
            if (m[i][j] == m[i][j + 1])
                cnt++;
    return cnt;
}

int pairs_in_cols(int m[][SIZE]) {
    int cnt = 0;
    for (int i = 0; i < SIZE - 1; i++)
        for (int j = 0; j < SIZE; j++)
            if (m[i][j] == m[i + 1][j])
                cnt++;
    return cnt;
}

int max_row(int m[][SIZE]) {
    int r = 0, c = 0;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (m[i][j] >= m[r][c]) {
                r = i;
                c = j;
            }
    return r;
}

int max_col(int m[][SIZE]) {
    int r = 0, c = 0;
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            if (m[i][j] >= m[r][c]) {
                r = i;
                c = j;
            }
    return c;
}
