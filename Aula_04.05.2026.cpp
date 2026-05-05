// Aula 04/05/2026
// Exercício Prático: Simulador de Page Fault em C++
// Nome: Leonardo Alberto da Silva

#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

struct TabelaDePagina {
    int numero_frame;
    char bit_validade; // 'v' ou 'i'
};

int main() {
    srand(time(0));

    const int TAM = 10;

    int MemoriaRam[TAM];
    TabelaDePagina tabela[TAM];

    // Inicialização
    for (int i = 0; i < TAM; i++) {
        MemoriaRam[i] = -1;
        tabela[i].numero_frame = -1;
        tabela[i].bit_validade = 'i';
    }

    // Iniciando memória RAM com 50%
    int count = 0;
    while (count < 5) {
        int frame = rand() % TAM;
        int pagina = rand() % TAM;

        // Usado para teste
        //cout << "Frame: " << frame << "   Pagina: " << pagina<<endl;

        if (MemoriaRam[frame] == -1 && tabela[pagina].numero_frame == -1) {
            MemoriaRam[frame] = pagina;
            tabela[pagina].numero_frame = frame;
            tabela[pagina].bit_validade = 'v';
            count++;
        }
    }

    // Estado inicial
    cout << "------------------------\n";
    cout << "ESTADO INICIAL\n";
    cout << "RAM: [ ";
    for (int i = 0; i < TAM; i++) {
        cout << MemoriaRam[i] << ", ";
    }
    cout << " ]\n";
    cout << "Tabela de Paginas: \n";

    for (int i = 0; i < TAM; i++) {
        cout << "Pag " << i << " -> Frame "
            << tabela[i].numero_frame
            << " [" << tabela[i].bit_validade << "]\n";
    }

    // Sequência de acessos
    int acessos[TAM] = { 1,2,3,4,5,6,7,8,9,1 };

    // Simulação de Acesso
    cout << "\n------------------------\n";
    cout << "INICIANDO SIMULACAO\n";

    for (int i = 0; i < TAM; i++) {
        int pag = acessos[i];

        cout << "\nCPU acessa pagina " << pag << endl;

        if (tabela[pag].bit_validade == 'v') {
            cout << "ACESSO OK -> Pagina ja esta na RAM (Frame "
                << tabela[pag].numero_frame << ")\n";
        }
        else {
            cout << "PAGE FAULT!\n";

            // procurar frame livre
            int frameLivre = -1;
            for (int j = 0; j < TAM; j++) {
                if (MemoriaRam[j] == -1) {
                    frameLivre = j;
                    break;
                }
            }

            // se não tiver livre, substitui aleatório
            if (frameLivre == -1) {
                frameLivre = rand() % TAM;

                int paginaRemovida = MemoriaRam[frameLivre];
                tabela[paginaRemovida].bit_validade = 'i';
                tabela[paginaRemovida].numero_frame = -1;

                cout << "Substituindo pagina " << paginaRemovida << endl;
            }

            // carregar nova página
            MemoriaRam[frameLivre] = pag;
            tabela[pag].numero_frame = frameLivre;
            tabela[pag].bit_validade = 'v';

            cout << "Pagina " << pag << " carregada no frame "
                << frameLivre << endl;
        }
    }

    // Estado final
    cout << "\n------------------------\n";
    cout << "ESTADO FINAL\n";
    cout << "RAM: [ ";
    for (int i = 0; i < TAM; i++) {
        cout << MemoriaRam[i] << ", ";
    }
    cout << " ]\n";

    return 0;
}