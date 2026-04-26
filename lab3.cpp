#include <iostream>
#include <vector>
#include <cstring>

using namespace std;

const int DOMINO_COUNT = 28;

struct Domino {
    int a, b;
    Domino(int x, int y) : a(x), b(y) {}
};

vector<Domino> generateAllDominoes() {
    vector<Domino> dominoes;
    for (int i = 0; i <= 6; i++) {
        for (int j = i; j <= 6; j++) {
            dominoes.push_back(Domino(i, j));
        }
    }
    return dominoes;
}

bool solve(vector<vector<int>>& matrix, vector<vector<bool>>& used,
    vector<bool>& dominoUsed, int n, int idx,
    const vector<Domino>& dominoes) {

    if (idx == n * n) {
        return true;
    }

    int i = idx / n;
    int j = idx % n;

    if (used[i][j]) {
        return solve(matrix, used, dominoUsed, n, idx + 1, dominoes);
    }

    if (j + 1 < n && !used[i][j + 1]) {
        int val1 = matrix[i][j];
        int val2 = matrix[i][j + 1];

        int x = min(val1, val2);
        int y = max(val1, val2);

        for (int k = 0; k < DOMINO_COUNT; k++) {
            if (!dominoUsed[k] && dominoes[k].a == x && dominoes[k].b == y) {
                dominoUsed[k] = true;
                used[i][j] = used[i][j + 1] = true;

                if (solve(matrix, used, dominoUsed, n, idx + 1, dominoes)) {
                    return true;
                }

                dominoUsed[k] = false;
                used[i][j] = used[i][j + 1] = false;
            }
        }
    }

    if (i + 1 < n && !used[i + 1][j]) {
        int val1 = matrix[i][j];
        int val2 = matrix[i + 1][j];

        int x = min(val1, val2);
        int y = max(val1, val2);

        for (int k = 0; k < DOMINO_COUNT; k++) {
            if (!dominoUsed[k] && dominoes[k].a == x && dominoes[k].b == y) {
                dominoUsed[k] = true;
                used[i][j] = used[i + 1][j] = true;

                if (solve(matrix, used, dominoUsed, n, idx + 1, dominoes)) {
                    return true;
                }

                dominoUsed[k] = false;
                used[i][j] = used[i + 1][j] = false;
            }
        }
    }

    return false;
}

int main() {
    int n;
    cout << "Введите размер матрицы N: ";
    cin >> n;

    if (n * n % 2 != 0) {
        cout << "Нельзя: количество клеток нечётное!" << endl;
        return 0;
    }

    vector<vector<int>> matrix(n, vector<int>(n));
    cout << "Введите матрицу " << n << "x" << n << " (числа от 0 до 6):\n";

    // Подсчёт количества каждого числа для быстрой проверки
    vector<int> count(7, 0);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> matrix[i][j];
            if (matrix[i][j] < 0 || matrix[i][j] > 6) {
                cout << "Ошибка: числа должны быть от 0 до 6!" << endl;
                return 0;
            }
            count[matrix[i][j]]++;
        }
    }

    int sum = 0;
    for (int i = 0; i <= 6; i++) {
        sum += i * count[i];
    }
    if (sum % 2 != 0) {
        cout << "Нельзя: сумма всех чисел нечётная!" << endl;
        return 0;
    }

    vector<Domino> dominoes = generateAllDominoes();
    vector<bool> dominoUsed(DOMINO_COUNT, false);
    vector<vector<bool>> used(n, vector<bool>(n, false));

    solve(matrix, used, dominoUsed, n, 0, dominoes))

    return 0;
}