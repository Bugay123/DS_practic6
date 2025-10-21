#include <iostream>
#include <omp.h>
using namespace std;

// === Приклад 1: PRIVATE ===
void example1() {
    cout << "\n=== Приклад 1: PRIVATE ===" << endl;
    int n = 8;
    #pragma omp parallel for private(n)
    for (int i = 0; i < 8; i++) {
        int a = i + 1;
        cout << "Thread " << omp_get_thread_num()
             << " has a value of a = " << a
             << " for i = " << i << endl;
    }
}

// === Приклад 2: SHARED ===
void example2() {
    cout << "\n=== Приклад 2: SHARED ===" << endl;
    const int n = 8;
    int a[n];
    for (int i = 0; i < n; i++) a[i] = i;

    #pragma omp parallel for shared(a)
    for (int i = 0; i < n; i++) {
        a[i] += i;
        cout << "Thread " << omp_get_thread_num()
             << " updated a[" << i << "] = " << a[i] << endl;
    }
}

// === Приклад 3: DEFAULT ===
void example3() {
    cout << "\n=== Приклад 3: DEFAULT(shared) ===" << endl;
    const int n = 5;
    int a[n], b[n], c[n];
    for (int i = 0; i < n; i++) { a[i] = i; b[i] = i * 2; }

    #pragma omp parallel for default(shared) private(a,b,c)
    for (int i = 0; i < n; i++) {
        c[i] = a[i] + b[i];
        cout << "Thread " << omp_get_thread_num()
             << " computed c[" << i << "] = " << c[i] << endl;
    }
}

// === Приклад 4: FIRSTPRIVATE ===
void example4() {
    cout << "\n=== Приклад 4: FIRSTPRIVATE ===" << endl;
    const int vlen = 10;
    int a[vlen];
    int indx = 4, n = 2;

    for (int i = 0; i < vlen; i++) a[i] = -i - 1;

    #pragma omp parallel default(none) firstprivate(indx) private(n) shared(a)
    {
        int TID = omp_get_thread_num();
        indx += n * TID;
        for (int i = indx; i < indx + n && i < vlen; i++)
            a[i] = TID + 1;
    }

    cout << "After the parallel region:\n";
    for (int i = 0; i < vlen; i++)
        cout << "a[" << i << "] = " << a[i] << endl;
}

// === Приклад 5: LASTPRIVATE ===
void example5() {
    cout << "\n=== Приклад 5: LASTPRIVATE ===" << endl;
    int a = 0;
    const int n = 6;

    #pragma omp parallel for private(a) lastprivate(a)
    for (int i = 0; i < n; i++) {
        a = i + 1;
        cout << "Thread " << omp_get_thread_num()
             << " has a = " << a << " for i = " << i << endl;
    }
    cout << "Value of a after parallel for: " << a << endl;
}

// === Приклад 6: REDUCTION (скалярний добуток) ===
void example6() {
    cout << "\n=== Приклад 6: REDUCTION (скалярний добуток) ===" << endl;
    int n = 10, chunk = 2;
    float a[10], b[10], result = 0.0;

    for (int i = 0; i < n; i++) {
        a[i] = i * 1.0;
        b[i] = i * 2.0;
    }

    #pragma omp parallel for default(shared) private(n) schedule(static,chunk) reduction(+:result)
    for (int i = 0; i < n; i++) {
        result = result + (a[i] * b[i]);
    }

    cout << "Final result = " << result << endl;
}

// === Приклад 7: nowait ===
void example7() {
    cout << "\n=== Приклад 7: nowait ===" << endl;
    const int n = 6;
    int a[n];
    for (int i = 0; i < n; i++) a[i] = i;

    #pragma omp parallel
    {
        #pragma omp for nowait
        for (int i = 0; i < n; i++) {
            a[i] = a[i] * 2;
            cout << "Thread " << omp_get_thread_num()
                 << " doubled a[" << i << "] = " << a[i] << endl;
        }

        #pragma omp single
        {
            cout << "Single thread section executed by thread "
                 << omp_get_thread_num() << endl;
        }
    }
}

// === Додаткове завдання: сума елементів масиву через REDUCTION ===
void task_sum_reduction() {
    cout << "\n=== Додаткове завдання: Сума елементів масиву (REDUCTION) ===" << endl;
    const int n = 10;
    int arr[n];
    for (int i = 0; i < n; i++) arr[i] = i + 1;
    int sum = 0;

    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }

    cout << "Sum of array elements = " << sum << endl;
}

// === Основна програма ===
int main() {
    cout << "Практична робота №6 — Опції в конструкції циклу OpenMP\n";

    example1();
    example2();
    example3();
    example4();
    example5();
    example6();
    example7();
    task_sum_reduction();

    cout << "\n=== Відповіді на питання ===" << endl;
    cout << "3. Параметр chunk у GUIDED допомагає контролювати мінімальний розмір блоку ітерацій.\n";
    cout << "4. Для передачі значення змінної всім потокам можна використати директиву COPYIN або SHARED." << endl;

    return 0;
}
