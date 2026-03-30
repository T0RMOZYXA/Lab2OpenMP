#include <iostream>
#include <fstream>
#include <iomanip>
#include <chrono>
#include <vector>
#include <random>
#include <string>
#include <omp.h>

using namespace std;
using namespace chrono;

// Функция чтения матрицы из файла (формат: первая строка N, затем N строк по N чисел)
vector<double> loadMatrix(const string& fname, int n) {
    ifstream in(fname);
    int size;
    in >> size;
    if (size != n) {
        cerr << "Ошибка: размер в файле " << fname << " (" << size << ") не совпадает с заданным (" << n << ")\n";
        exit(1);
    }
    vector<double> mat(n * n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            in >> mat[i * n + j];
        }
    }
    return mat;
}

void saveMatrix(const vector<double>& mat, int n, const string& fname) {
    ofstream out(fname);
    out << fixed << setprecision(12);
    out << n << '\n';
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            out << mat[i * n + j];
            if (j != n - 1) out << ' ';
        }
        out << '\n';
    }
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        cerr << "Использование: " << argv[0] << " <N> <A_file> <B_file> <C_file> [threads]\n";
        return 1;
    }

    int N = stoi(argv[1]);
    string A_file = argv[2];
    string B_file = argv[3];
    string C_file = argv[4];
    int threads = (argc >= 6) ? stoi(argv[5]) : 1;

    // Загружаем матрицы из файлов
    vector<double> A = loadMatrix(A_file, N);
    vector<double> B = loadMatrix(B_file, N);
    vector<double> C(N * N, 0.0);

    omp_set_num_threads(threads);

    auto start = high_resolution_clock::now();

#pragma omp parallel for
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            double sum = 0.0;
            for (int k = 0; k < N; ++k) {
                sum += A[i * N + k] * B[k * N + j];
            }
            C[i * N + j] = sum;
        }
    }

    auto end = high_resolution_clock::now();
    double elapsed = duration<double>(end - start).count();

    saveMatrix(C, N, C_file);

    // Выводим время в stdout, чтобы Python мог его прочитать
    cout << elapsed << endl;

    return 0;
}