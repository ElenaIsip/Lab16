#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Прототипы функций
double* full_elements(double *ptr_array, int size);
double* calc_elements(double *ptr_array, int size);
int put_elements(double *ptr_array, int size);

int main(void) {
    // 1. Объявление указателя на одномерный динамический массив
    double *ptr_array = NULL;
    double *result_array = NULL; // Для нового массива (результата)
    
    int size = 0;

    srand((unsigned)time(NULL));

    // 2. Ввод размера массива с клавиатуры
    printf("Введите размер массива > ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Некорректный размер.\n");
        return -1;
    }

    // 3. Выделение памяти под массив с помощью malloc
    ptr_array = (double*)malloc(size * sizeof(double));
    
    // Проверка на успешное выделение памяти
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    // 4. Заполнение массива значениями (вызов функции)
    full_elements(ptr_array, size);
    
    // Печать исходного массива (для наглядности)
    printf("\n--- Исходный массив ---\n");
    put_elements(ptr_array, size);

    // 5. Выполнение преобразования и формирование НОВОГО массива
    result_array = calc_elements(ptr_array, size);
    if (result_array == NULL) {
        puts("error");
        free(ptr_array); // Освобождаем память в случае ошибки
        return -1;
    }

    // 6. Вывод на экран значений элементов двух массивов
    printf("\n--- Преобразованный массив ---\n");
    put_elements(result_array, size);

    // 7. Удаление динамических массивов
    free(ptr_array);
    free(result_array);
    
    printf("\nПамять успешно очищена.\n");

    return 0;
}

// Функция заполнения массива значениями
double* full_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return NULL;
    
    for (int i = 0; i < size; i++) {
        // Заполняем случайными вещественными числами от 1.0 до 100.0
        ptr_array[i] = (rand() % 10000) / 100.0; 
    }
    return ptr_array;
}

// Функция печати элементов массива
int put_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return -1;

    for (int i = 0; i < size; i++) {
        printf("Элемент [%d]: %.2lf\n", i, ptr_array[i]);
    }
    return 0;
}

double* calc_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return NULL;

    // Выделяем память под новый массив результата
    double *new_array = (double*)malloc(size * sizeof(double));
    if (new_array == NULL) {
        return NULL; // Ошибка выделения памяти
    }

   
    for (int i = 0; i < size; i++) {
        new_array[i] = ptr_array[i] * ptr_array[i]; 
    }

    return new_array; // Возвращаем указатель на новый массив
}
