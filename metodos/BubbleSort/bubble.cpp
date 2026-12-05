#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <thread>
#include <fstream>
#include <filesystem>
#include "../../base/base.h"
using namespace std;
using namespace std::chrono;

void bubbleSort(vector<int> &);
void exibeVetor(vector<int>);
void geraRelatorio(vector<int>, int, double);
void atualizaContador();
int retornaContador();

int contComparacoes = 0, contTrocas = 0;

int main()
{
    vector<int> vetor;
    int N;

    cout << "Digite o valor de N: ";
    cin >> N;

    geraVetorAleatorio(vetor, N);
    // geraVetorCrescente(vetor, N);
    // inverteVetor(vetor);
    // geraVetorQuaseOrdenado(vetor, N);
    // geraVetorRepetido(vetor, N);

    auto inicio = steady_clock::now();

    bubbleSort(vetor);

    auto fim = steady_clock::now();
    
    duration<double> tempo = fim - inicio;

    geraRelatorio(vetor, N, tempo.count());

    if (estaOrdenado(vetor))
        cout <<"Vetor ordenado!" << endl;
    else
        cout <<"Vetor não-ordenado!" << endl;
    
    // exibeVetor(vetor);
}

void bubbleSort(vector<int> &v)
{
    int n = v.size();

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (v.at(j) > v.at(j + 1))
            {
                swap(v.at(j), v.at(j + 1));
                contTrocas++;
            }
            contComparacoes++;
        }
    }
}

void exibeVetor(vector<int> vetor)
{
    for (int i = 0; i < vetor.size(); i++)
    {
        if (i > 1 && i % 50 == 0)
            cout << endl;
        cout << vetor.at(i) << " ";
    }
    cout << endl;
}

int retornaContador(){
    //Caso o arquivo não exista
    if(!filesystem::exists("relatorios/contadorRelatorios.txt")){
        ofstream novo("relatorios/contadorRelatorios.txt");
        novo << 0;
        return 0;
    }

    ifstream contador("relatorios/contadorRelatorios.txt");
    int numero = 0;

    if (!contador || !(contador >> numero)) {
        cerr << "Erro ao abrir o arquivo do contador"<<endl;
        return 0;
    }
    return numero;
}

void atualizaContador(){
    int novoValor = retornaContador() + 1;

    ofstream contador("relatorios/contadorRelatorios.txt");

    if(!contador.is_open())
        cout<<"Erro ao abrir o arquivo"<<endl;

    contador << novoValor;

    contador.close();
}

void geraRelatorio(vector<int> vetor, int N, double tempo){
    ofstream arquivo("relatorios/relatorio" + to_string(retornaContador()) + ".txt");

    if(!arquivo.is_open())
        cout<<"Erro ao abrir o arquivo"<<endl;
    else{
        if (estaOrdenado(vetor))
            arquivo <<"Vetor ordenado!" << endl;
        else
            arquivo <<"Vetor não-ordenado!" << endl;
        
        arquivo << "N: " << N << endl;
        arquivo << "Quantidade de comparações: " << contComparacoes << endl;
        arquivo << "Quantidade de trocas: " << contTrocas << endl;
        arquivo << "Tempo: " << fixed << setprecision(2) << tempo << " segundos"<< endl;
        
        arquivo.close();
        atualizaContador();
    }
}