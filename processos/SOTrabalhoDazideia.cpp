#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <mutex>
#include <cctype>

using namespace std;

int n, m;
vector<string> grid;
vector<string> palavras;

mutex mtx;

struct Resultado {
    string palavra;
    int x, y;
    string direcao;
    bool encontrada = false;
};

vector<Resultado> resultados;

// grid colorido
vector<vector<string>> gridColor;

int dx[8] = {0, 0, -1, 1, -1, -1, 1, 1};
int dy[8] = {1, -1, 0, 0, 1, -1, 1, -1};

string dirNome[8] = {
    "direita", "esquerda", "cima", "baixo",
    "diag direita cima", "diag esquerda cima",
    "diag direita baixo", "diag esquerda baixo"
};
//Verifica se as coordenadas estão dentro da matriz
bool dentro(int x, int y) {
    return x >= 0 && x < n && y >= 0 && y < m;
}

//Marca as palavras com cor para facilitar a vizualização
void marcarPalavra(int x, int y, int dir, string palavra) {
    for (int k = 0; k < palavra.size(); k++) {
        char letra = toupper(grid[x][y]);

        // Verde dazidéia
        gridColor[x][y] = "\033[1;32m" + string(1, letra) + "\033[0m";

        x += dx[dir];
        y += dy[dir];
    }
}

void buscar(int idx) {
    string palavra = palavras[idx];
    Resultado res;
    res.palavra = palavra;
    //Percorre a matriz
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {

            for (int d = 0; d < 8; d++) {
                int x = i, y = j;
                int k;
                
                for (k = 0; k < palavra.size(); k++) {
                    if (!dentro(x, y) || tolower(grid[x][y]) != palavra[k])
                        break;

                    x += dx[d];
                    y += dy[d];
                }
                //achou uma palavra
                if (k == palavra.size()) {
                    lock_guard<mutex> lock(mtx); //Evita erros com threads

                    res.encontrada = true;
                    res.x = i + 1;
                    res.y = j + 1;
                    res.direcao = dirNome[d];

                    marcarPalavra(i, j, d, palavra);
                    resultados[idx] = res;
                    return;
                }
            }
        }
    }

    resultados[idx] = res;
}

int main() {
    cin >> n >> m;
    grid.resize(n);

    for (int i = 0; i < n; i++) {
        cin >> ws;//ignora espacos em branco
        getline(cin, grid[i]);
    }

    string palavra;
    while (cin >> palavra) {
        bool valida = true;

        for (char c : palavra) {
            if (!isalpha(c)) {
                valida = false;
                break;
            }
        }

        if (!valida) continue;
        if (palavra.size() > 46) continue;

        palavras.push_back(palavra);
    }

    resultados.resize(palavras.size());

    // Inicializa grid colorido 
    gridColor.resize(n, vector<string>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            gridColor[i][j] = string(1, grid[i][j]);
        }
    }

    vector<thread> threads;
    //Cria uma thread por palavra
    for (int i = 0; i < palavras.size(); i++) {
        threads.emplace_back(buscar, i);
    }

    for (auto &t : threads) {
        t.join();//Espera todas as threads terminarem antes de prosseguir
    }

    // Imprime matriz colorida
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cout << gridColor[i][j];
        }
        cout << endl;
    }

    // Imprime resultados
    for (auto &r : resultados) {
        if (r.encontrada) {
            cout << r.palavra << " – (" << r.x << "," << r.y << "): " << r.direcao << endl;
        } else {
            cout << r.palavra << ": nao encontrada" << endl;
        }
    }

    return 0;
}