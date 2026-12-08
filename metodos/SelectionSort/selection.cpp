#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <thread>
#include <fstream>
#include <filesystem>
// #include <base.h>
#include "../../base/base.h"
using namespace std;
using namespace std::chrono;

void exibeVetor(vector<int>);
void geraRelatorio(vector<int>, int, int, double);
void atualizaContador();
int retornaContador();

void selectionSort(vector<int>&);

int contComparacoes = 0, contTrocas = 0, seed = 13;

int main(){
    vector<int> N = {100, 1000, 5000, 10000};
    int contRelatorio = retornaContador();

    for(int i = 0; i < N.size(); i++){
        vector<int> vetor;

        geraVetorAleatorio(vetor, N.at(i), seed);
        // geraVetorCrescente(vetor, N.at(i));
        // inverteVetor(vetor);
        // geraVetorQuaseOrdenado(vetor, N.at(i), seed);
        // geraVetorRepetido(vetor, N.at(i), seed);
    
        auto inicio = steady_clock::now();
        
        selectionSort(vetor);
        
        auto fim = steady_clock::now();
        
        duration<double, milli> tempo = fim - inicio;
        
        geraRelatorio(vetor, N.at(i), contRelatorio, tempo.count());
        
        if (estaOrdenado(vetor))
            cout <<"Vetor ordenado!" << endl;
        else{
            cout <<"Vetor não-ordenado!" << endl;
            exibeVetor(vetor);
        }
        
        // exibeVetor(vetor);

        contTrocas = 0, contComparacoes = 0;

    }
    atualizaContador();
}

void selectionSort(vector<int>& v) {
    int n = v.size();

    for (int i = 0; i < n - 1; i++) {
        int menor = i;

        for (int j = i + 1; j < n; j++) {
            contComparacoes++;
            if (v[j] < v[menor]) {
                menor = j;
            }
        }

        //Não considero esse if que checa o menor valor como comparação entre chaves, por isso ele não incrementa o contador
        if (menor != i) {
            swap(v[i], v[menor]);
            contTrocas++;
        }
    }
}

void exibeVetor(vector<int> vetor){
    for (int i = 0; i < vetor.size(); i++)
    {
        if (i > 1 && i % 50 == 0)
            cout << endl;
        cout << vetor.at(i) << " ";
    }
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

void geraRelatorio(vector<int> vetor, int N, int contRelatorio, double tempo){
    ofstream arquivo("relatorios/relatorio" + to_string(contRelatorio) + ".txt", ios::app);

    if(!arquivo.is_open())
        cout<<"Erro ao abrir o arquivo"<<endl;
    else{
        arquivo << "N: " << N << endl;

        if (estaOrdenado(vetor))
            arquivo <<"Vetor ordenado!" << endl;
        else
            arquivo <<"Vetor não-ordenado!" << endl;
        
        arquivo << "Quantidade de comparações: " << contComparacoes << endl;
        arquivo << "Quantidade de trocas: " << contTrocas << endl;
        arquivo << "Tempo: " << fixed << setprecision(4) << tempo << " ms"<< endl;
        arquivo << "-------------------------------------"<<endl;
        
        arquivo.close();
    }
}