#include <iostream>
#include <cmath>
using namespace std;
const double PI = 3.14159265358979323846;
// Функция за пресмятане на лицето
double liceNaUsporednik(double a, double b, double ugulGradusi) {
    double ugulRadiani = ugulGradusi * PI / 180.0;
    return a * b * sin(ugulRadiani);
}
// Функция за намиране на най-голямата площ и номера на фигурата 
double naiGolqmaPlosht(double* ploshti, int n, int* nomerMax) {
    double maxPlosht = ploshti[0];
    *nomerMax = 0;

    for (int i = 1; i < n; i++) {
        if (ploshti[i] > maxPlosht) {
            maxPlosht = ploshti[i];
            *nomerMax = i;
        }
    }

    return maxPlosht;
}
// Функция за сортиране на успоредниците и лицата им по площ (възходящо)
void sortiraiPoPlosht(double* a, double* b, double* ugul, double* ploshti, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (ploshti[j] > ploshti[j + 1]) {
                // Размяна на лицата
                double temp = ploshti[j];
                ploshti[j] = ploshti[j + 1];
                ploshti[j + 1] = temp;

                // Размяна на страна a
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;

                // Размяна на страна b
                temp = b[j];
                b[j] = b[j + 1];
                b[j + 1] = temp;

                // Размяна на ъгъла
                temp = ugul[j];
                ugul[j] = ugul[j + 1];
                ugul[j + 1] = temp;
            }
        }
    }
}

int main() {
    int n;
    cout << "Kolko usporednika shte vuvejdate? ";
    cin >> n;

    // Динамични масиви (с указатели) за данните на успоредниците и техните лица
    double* a = new double[n];
    double* b = new double[n];
    double* ugul = new double[n];
    double* ploshti = new double[n];

    // Въвеждане на данните и смятане на лицата
    for (int i = 0; i < n; i++) {
        cout << "\nUsporednik " << i + 1 << ":" << endl;
        cout << "Strana a: ";
        cin >> a[i];
        cout << "Strana b: ";
        cin >> b[i];
        cout << "Ugul v gradusi: ";
        cin >> ugul[i];

        ploshti[i] = liceNaUsporednik(a[i], b[i], ugul[i]);
    }

    // Извеждане на въведените успоредници и лицата им
    cout << "\nVuvedeni Usporednici" << endl;
    for (int i = 0; i < n; i++) {
        cout << "№" << i + 1
            << " | a = " << a[i]
            << ", b = " << b[i]
            << ", ugul = " << ugul[i]
            << " | Lice = " << ploshti[i] << endl;
    }

    // Намиране на най-голямата площ
    int indeksMax = 0;
    double maxS = naiGolqmaPlosht(ploshti, n, &indeksMax);

    cout << "\nNai golqma plosht ima usporednik №" << indeksMax + 1
        << " (a = " << a[indeksMax]
        << ", b = " << b[indeksMax]
        << ", ugul = " << ugul[indeksMax] << ")"
        << " с lice: " << maxS << endl;

    // Сортиране по площ
    sortiraiPoPlosht(a, b, ugul, ploshti, n);

    // Извеждане
    cout << "\nSortirani po plosht (ot nai maluk kum nai golqm)" << endl;
    for (int i = 0; i < n; i++) {
        cout << "a = " << a[i]
            << ", b = " << b[i]
            << ", ugul = " << ugul[i]
            << " -> Lice = " << ploshti[i] << endl;
    }
    return 0;
}