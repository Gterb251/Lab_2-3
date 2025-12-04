#include <iostream> // Для ввода/вывода через консоль (cin, cout)
#include <cstring>  // Для работы со строками (char[]) 

using namespace std;
 
void inputData(float *data, int n)
{
    string str;
    
    cout << "Enter parameters: ";

    for (int i = 0; i < n; ++i) {
        cin >> *(data + i); // Вводим значения
        if (cin.fail()) throw "Incorrect enter data!\n";
    }
    
    getline(cin, str);
    if (!str.empty()) throw "Incorrect enter data!\n";

    return;
}

float average(const float *p, int n)
{
    float ave = 0;

    for (int i = 0; i < n; ++i) ave += *(p + i); // Находим сумму всех значений
    ave /= n; // Делим на кол-во значений и получаем среднее значение

    return ave;
}

float minValue(const float* p, int n)
{
    float min = *p;

    for (int i = 1; i < n; ++i) {
        if (min > *(p + i)) min = *(p + i);
    }
    
    return min;
}

float maxValue(const float* p, int n)
{
    float max = *p;

    for (int i = 1; i < n; ++i) {
        if (max < *(p + i)) max = *(p + i);
    }
    
    return max;
}

float *filterAboveAverage(float *p, int n, float ave, int& newCount)
{
    for (int i = 0; i < n; ++i) {
        if (*(p + i) > ave) ++newCount; // Считаем сколько подходящих элементов в массиве
    }

    float *aboveAverage = new float[newCount]; // Выделяем память под новый массив
    if (!aboveAverage) return 0;

    for (int i = 0, j = 0; i < n; ++i) {
        if (*(p + i) > ave) {
            *(aboveAverage + j) = *(p + i); // Добавляем соответствующее значение в новый массив
            ++j;
        }
    }

    return aboveAverage;
}

// --- Главная функция программы ---
int main()
{
    string str;
    int n = 0, newCount = 0;
    float ave;
    float *p;
    float *aboveAverage;

    cout << "=== Sensor data analysis ===\n";
    cout << "Enter number of parameters: ";

    cin >> n; // Вводим кол-во значений
    getline(cin, str);
    if (!str.empty() || !n) {
        cout << "Incorrect enter data!\n";
        return 0;
    }
    
    p = new float[n]; // Выделяем память под массив
    if (!p) {
        cout << "Memory not allocate!\n";
        return 0;
    }

    try
    {
        inputData(p, n);
    }
    catch(const char *error)
    {
        cout << error;
        delete [] p;
        return 0;
    }
    
    ave = average(p, n);
    
    cout << "\n" << "Average value: " << ave << "\n";
    cout << "Minimum: " << minValue(p, n) << "\n";
    cout << "Maximum: " << maxValue(p, n) << "\n";

    aboveAverage = filterAboveAverage(p, n, ave, newCount);
    if (!aboveAverage) {
        cout << "Memory not allocate!\n";
        return 0;
    }
    
    cout << "\nParameters above average: \n";
    for (int i = 0; i < newCount; ++i) cout << *(aboveAverage + i) << " ";
    cout << "\n";

    delete [] p; // Освобождаем память старого массива
    delete [] aboveAverage; // Освобождаем память нового массива

    return 0;
}
