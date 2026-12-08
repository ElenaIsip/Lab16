#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Прототипы функций (строго по заданию)
double* full_elements(double *ptr_array, int size);
double* calc_elements(double *ptr_array, int size);
int put_elements(double *ptr_array, int size);


double* full_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return NULL;

    for (int i = 0; i < size; i++) {
        double scale = rand() / (double)RAND_MAX;
        ptr_array[i] = -5.0 + scale * 20.0;
    }
    return ptr_array;
}


double* calc_elements(double *ptr_array, int size) {
    if (ptr_array == NULL || size == 0) return NULL;

    // Ищем индекс ПОСЛЕДНЕГО отрицательного элемента
    int last_neg_index = -1;
    for (int i = size - 1; i >= 0; i--) {
        if (ptr_array[i] < 0) {
            last_neg_index = i;
            break;
        }
    }

    int count = (last_neg_index == -1) ? size : last_neg_index;

    if (count == 0) {
        // Первый же элемент отрицательный (или массив пуст) -> нечего возвращать
        return NULL; 
    }

    // Выделяем память под новый массив
    double *result = (double*)malloc(count * sizeof(double));
    if (result == NULL) {
        printf("Ошибка выделения памяти!\n");
        exit(1);
    }

    // Заполняем в ОБРАТНОМ порядке
    // Идем по исходному массиву с конца диапазона (count-1) до 0
    for (int i = 0; i < count; i++) {
        result[i] = ptr_array[count - 1 - i];
    }

    return result;
}


int put_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) {
        printf("[Массив пуст / NULL]\n");
        return 0;
    }
    
    printf("[Размер: %d] ", size);
    for (int i = 0; i < size; i++) {
        printf("%.2f ", ptr_array[i]);
    }
    printf("\n");
    return size;
}


int main() {
    srand(time(NULL));

    // Генерация размеров (от 10 до 50)
    int n = 10 + rand() % 41;
    int m = 10 + rand() % 41;
    int k = 10 + rand() % 41;

    printf("Размеры массивов: A=%d, B=%d, C=%d\n\n", n, m, k);

    // Выделение памяти
    double *a = (double*)malloc(n * sizeof(double));
    double *b = (double*)malloc(m * sizeof(double));
    double *c = (double*)malloc(k * sizeof(double));

    // Заполнение (через функцию full_elements)
    full_elements(a, n);
    full_elements(b, m);
    full_elements(c, k);

    // Вывод исходных массивов
    printf("Массив A: "); put_elements(a, n);
    printf("Массив B: "); put_elements(b, m);
    printf("Массив C: "); put_elements(c, k);
    printf("\n");

    
    int total_size = n + m + k;
    double *combined = (double*)malloc(total_size * sizeof(double));

    // Копируем A, B, C в combined
    int idx = 0;
    for (int i = 0; i < n; i++) combined[idx++] = a[i];
    for (int i = 0; i < m; i++) combined[idx++] = b[i];
    for (int i = 0; i < k; i++) combined[idx++] = c[i];

    // Вызов функции обработки
    double *d = calc_elements(combined, total_size);

    // Вычисляем размер массива D
    int size_d = 0;
    if (d != NULL) {
      
        int last_neg = -1;
        for (int i = total_size - 1; i >= 0; i--) {
            if (combined[i] < 0) { last_neg = i; break; }
        }
        size_d = (last_neg == -1) ? total_size : last_neg;
    }

   
    printf("--- Результат (Вариант 22) ---\n");
    printf("Массив D: ");
    put_elements(d, size_d);


    free(a);
    free(b);
    free(c);
    free(combined);
    if (d != NULL) free(d);

    return 0;
}
