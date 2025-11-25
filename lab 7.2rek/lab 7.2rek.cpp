#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

void CreateRow(int** a, const int rowNo, const int N, const int Low,
    const int High, int colNo) {
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < N - 1) {
        CreateRow(a, rowNo, N, Low, High, colNo + 1);
    }
}

void CreateRows(int** a, const int N, const int Low, const int High, int rowNo) {
    CreateRow(a, rowNo, N, Low, High, 0);
    if (rowNo < N - 1) {
        CreateRows(a, N, Low, High, rowNo + 1);
    }
}

void PrintRow(int** a, const int rowNo, const int N, int colNo) {
    cout << setw(4) << a[rowNo][colNo];
    if (colNo < N - 1) {
        PrintRow(a, rowNo, N, colNo + 1);
    }
    else {
        cout << endl;
    }
}

void PrintRows(int** a, const int N, int rowNo) {
    PrintRow(a, rowNo, N, 0);
    if (rowNo < N - 1) {
        PrintRows(a, N, rowNo + 1);
    }
    else {
        cout << endl;
    }
}

void SearchMinEven(int** a, const int N, int i, int& minEven) {
    if (i >= N) {
        return;
    }

    int currentElement = a[i][N - 1 - i];

    if (currentElement % 2 == 0) {
        if (currentElement < minEven) {
            minEven = currentElement;
        }
    }

    SearchMinEven(a, N, i + 1, minEven);
}

bool CheckForEven(int** a, const int N, int i) {
    if (i >= N) {
        return false;
    }

    if (a[i][N - 1 - i] % 2 == 0) {
        return true;
    }

    return CheckForEven(a, N, i + 1);
}

int main() {
    setlocale(LC_ALL, "Ukrainian");
    srand((unsigned)time(NULL));

    int N;
    cout << "N = ";
    cin >> N;
    cout << endl;

    if (N <= 0) {
        cout << "Розмір матриці має бути додатнім." << endl;
        return 0;
    }

    int** a = new int* [N];
    for (int i = 0; i < N; i++) {
        a[i] = new int[N];
    }

    int Low = -9, High = 9;

    CreateRows(a, N, Low, High, 0);

    cout << "Створена матриця:" << endl;
    PrintRows(a, N, 0);

    if (CheckForEven(a, N, 0)) {
        int minEven = numeric_limits<int>::max();

        SearchMinEven(a, N, 0, minEven);

        cout << "Мінімальний парний елемент на побічній діагоналі = " << minEven << endl;
    }
    else {
        cout << "На побічній діагоналі немає парних елементів." << endl;
    }

    for (int i = 0; i < N; i++) {
        delete[] a[i];
    }
    delete[] a;

    return 0;
}