#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <windows.h>

using namespace std;

// Запис тестового бінарного файлу
void createBinaryFile(const string& filename) {
    ofstream fout(filename, ios::binary);

    int sizeV0 = 3;
    int V0[] = { 1, 2, 2 };

    fout.write((char*)&sizeV0, sizeof(sizeV0));
    fout.write((char*)V0, sizeV0 * sizeof(int));

    int N = 4;
    fout.write((char*)&N, sizeof(N));

    int sizes[] = { 5, 3, 4, 6 };

    int V1[] = { 1, 2, 2, 3, 4 };
    int V2[] = { 1, 2, 3 };
    int V3[] = { 2, 2, 1, 5 };
    int V4[] = { 1, 1, 2, 2, 3, 4 };

    int* vectors[] = { V1, V2, V3, V4 };

    for (int i = 0; i < N; i++) {
        fout.write((char*)&sizes[i], sizeof(int));
        fout.write((char*)vectors[i], sizes[i] * sizeof(int));
    }

    fout.close();
}

// Читання одного вектора
vector<int> readVector(ifstream& fin) {
    int size;
    fin.read((char*)&size, sizeof(size));

    vector<int> v(size);

    fin.read((char*)v.data(), size * sizeof(int));

    return v;
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    string filename = "vectors.bin";

    // створюємо файл для перевірки
    createBinaryFile(filename);

    ifstream fin(filename, ios::binary);

    if (!fin) {
        cout << "Не вдалося відкрити файл!" << endl;
        return 1;
    }

    vector<int> V0 = readVector(fin);

    int N;
    fin.read((char*)&N, sizeof(N));

    sort(V0.begin(), V0.end());

    int count = 0;

    for (int i = 1; i <= N; i++) {
        vector<int> Vi = readVector(fin);

        sort(Vi.begin(), Vi.end());

        if (includes(Vi.begin(), Vi.end(),
            V0.begin(), V0.end())) {
            count++;
        }
    }

    fin.close();

    cout << "Кількість векторів = " << count << endl;

    return 0;
}