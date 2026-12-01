
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <locale.h>
#include <math.h>

#define N 1000

double* full_elements(double* ptr_array, int n);
int put_elements(double* ptr_array, int n);
double* calc_elements(double* ptr_array, int n);

double sum_elements(double* ptr_array, int begin, int end);
int find_element(double* ptr_array, int n, double element);

double max_until_k(double* ptr_array, int n, int k);


/* Заполнение массива */
double* full_elements(double* ptr_array, int n) {
    if (ptr_array == NULL || n <= 0) {
        return NULL;
    }

    printf("\nВведите элементы массива:\n");

    for (int i = 0; i < n; i++) {
        printf("array[%d] = ", i + 1);

        if (scanf("%lf", &ptr_array[i]) != 1) {
            printf("Ошибка ввода.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            return NULL;
        }
    }

    return ptr_array;
}


/* Вывод массива */
int put_elements(double* ptr_array, int n) {
    if (ptr_array == NULL || n <= 0) {
        return -1;
    }

    printf("\nЭлементы массива:\n");

    for (int i = 0; i < n; i++) {
        printf("array[%d] = %.3lf\n",
            i + 1, ptr_array[i]);
    }

    return 0;
}


/* Обработка массива: вариант 4 — возведение в квадрат */
double* calc_elements(double* ptr_array, int n) {
    if (ptr_array == NULL || n <= 0) {
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        ptr_array[i] = ptr_array[i] * ptr_array[i];
    }

    return ptr_array;
}


/* Сумма элементов от begin до end включительно */
double sum_elements(double* ptr_array, int begin, int end) {
    if (ptr_array == NULL || begin < 0 || end < begin) {
        return NAN;
    }

    double sum = 0.0;

    for (int i = begin; i <= end; i++) {
        sum += ptr_array[i];
    }

    return sum;
}


/* Поиск элемента, равного заданному значению */
int find_element(double* ptr_array, int n, double element) {
    if (ptr_array == NULL || n <= 0) {
        return -1;
    }

    for (int i = 0; i < n; i++) {
        if (fabs(ptr_array[i] - element) < 1e-9) {
            return i;
        }
    }

    return -1;
}


/* Поиск максимального элемента до позиции K включительно */
double max_until_k(double* ptr_array, int n, int k) {
    if (ptr_array == NULL || n <= 0 || k < 1 || k > n) {
        return NAN;
    }

    double max = ptr_array[0];

    for (int i = 1; i < k; i++) {
        if (ptr_array[i] > max) {
            max = ptr_array[i];
        }
    }

    return max;
}


int main(void) {
    setlocale(LC_ALL, "");

    double array[N];

    int size;
    int choice;

    printf("=== Практическая работа №14 ===\n");
    printf("Вариант 4\n");

    printf("\nВведите размер массива (1..%d): ", N);

    if (scanf("%d", &size) != 1 || size <= 0 || size > N) {
        printf("Некорректный размер массива.\n");
        return 1;
    }

    /* Заполнение массива */
    if (full_elements(array, size) == NULL) {
        return 1;
    }

    do {
        printf("\n========== МЕНЮ ==========\n");
        printf("1. Вывести массив\n");
        printf("2. Обработать массив (возвести элементы в квадрат)\n");
        printf("3. Найти сумму элементов от begin до end\n");
        printf("4. Найти заданный элемент\n");
        printf("5. Найти максимум до позиции K включительно\n");
        printf("0. Выход\n");

        printf("\nВыберите пункт: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода.\n");

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            continue;
        }

        switch (choice) {

            /* Вывод массива */
        case 1:
            put_elements(array, size);
            break;


            /* Обработка массива */
        case 2:
            printf("\nИсходный массив:\n");
            put_elements(array, size);

            calc_elements(array, size);

            printf("\nМассив после возведения элементов в квадрат:\n");
            put_elements(array, size);
            break;


            /* Сумма элементов */
        case 3: {
            int begin, end;

            printf("Введите начальный индекс (1..%d): ", size);

            if (scanf("%d", &begin) != 1) {
                printf("Ошибка ввода.\n");
                break;
            }

            printf("Введите конечный индекс (1..%d): ", size);

            if (scanf("%d", &end) != 1) {
                printf("Ошибка ввода.\n");
                break;
            }

            if (begin < 1 || end > size || begin > end) {
                printf("Некорректные индексы.\n");
                break;
            }

            double sum = sum_elements(array, begin - 1, end - 1);

            printf("Сумма элементов от %d до %d = %.3lf\n",
                begin, end, sum);

            break;
        }


              /* Поиск элемента */
        case 4: {
            double element;

            printf("Введите искомый элемент: ");

            if (scanf("%lf", &element) != 1) {
                printf("Ошибка ввода.\n");
                break;
            }

            int index = find_element(array, size, element);

            if (index != -1) {
                printf("Элемент найден на позиции %d.\n",
                    index + 1);
            }
            else {
                printf("Элемент не найден.\n");
            }

            break;
        }


              /* Максимальный элемент до K */
        case 5: {
            int k;

            printf("Введите позицию K (1..%d): ", size);

            if (scanf("%d", &k) != 1) {
                printf("Ошибка ввода.\n");
                break;
            }

            if (k < 1 || k > size) {
                printf("Некорректная позиция K.\n");
                break;
            }

            double max = max_until_k(array, size, k);

            printf("Максимальный элемент до позиции %d включительно: %.3lf\n",
                k, max);

            break;
        }


        case 0:
            printf("\nПрограмма завершена.\n");
            break;


        default:
            printf("Неверный пункт меню.\n");
        }

    } while (choice != 0);

    return 0;
}