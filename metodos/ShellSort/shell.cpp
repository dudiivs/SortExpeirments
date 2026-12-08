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
void geraRelatorioGeral(vector<double>, vector<double>, vector<double>, vector<int>);
void atualizaContador();
int retornaContador();

void shellSort(vector<int>& vetor);

int contComparacoes = 0, contTrocas = 0, seed = 13, loops = 5;

int main(){
    vector<int> N = {100, 1000, 5000, 10000};
    vector<double> mediaTempo (N.size(), 0.0);
    vector<double> mediaTrocas (N.size(), 0.0);
    vector<double> mediaComparacoes (N.size(), 0.0);

    for(int l = 0; l < loops; l++){
        for(int i = 0; i < N.size(); i++){
            vector<int> vetor;

            geraVetorAleatorio(vetor, N.at(i), seed);
            // geraVetorCrescente(vetor, N.at(i));
            // inverteVetor(vetor, N.at(i));
            // geraVetorQuaseOrdenado(vetor, N.at(i), seed);
            // geraVetorRepetido(vetor, N.at(i), seed);

            auto inicio = steady_clock::now();

            shellSort(vetor);

            auto fim = steady_clock::now();

            duration<double, milli> tempo = fim - inicio;

            mediaTempo.at(i) += tempo.count();
            mediaTrocas.at(i) += (contTrocas * 1.0);
            mediaComparacoes.at(i) += (contComparacoes * 1.0);

            geraRelatorio(vetor, N.at(i), retornaContador(), tempo.count());

            if (estaOrdenado(vetor))
                cout <<"Vetor ordenado!" << endl;
            else{
                cout <<"Vetor não-ordenado!" << endl;
                exibeVetor(vetor);
            }

            contTrocas = 0, contComparacoes = 0;
        }

        atualizaContador();
    }

    geraRelatorioGeral(mediaTempo, mediaTrocas, mediaComparacoes, N);
}

void shellSort(vector<int>& v) {
    
    for (int gap = v.size() / 2; gap > 0; gap /= 2) {

        for (int i = gap; i < v.size(); i++) {

            int chave = v.at(i);
            int j = i;

            while (j >= gap) {
                contComparacoes++;
                if (v.at(j - gap) > chave) {
                    v.at(j) = v.at(j - gap);
                    contTrocas++;
                    j -= gap;
                }
                else
                    break;
            }

            v.at(j) = chave;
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

void geraRelatorioGeral(vector<double> mediaTempo, vector<double> mediaTrocas, vector<double> mediaComparacoes, vector<int> N){
    ofstream arquivo("relatorios/relatorioGeral" + to_string(retornaContador()) + ".txt");

    if(!arquivo.is_open())
        cout<<"Erro ao abrir o arquivo"<<endl;
    else{
        for(int i = 0; i < N.size(); i ++){
            arquivo << "N: " << N.at(i) << endl;
            arquivo << "Média de Tempo: " << mediaTempo.at(i) / (loops * 1.0) << endl;
            arquivo << "Média de Trocas: " << mediaTrocas.at(i) / (loops * 1.0) << endl;
            arquivo << "Média de Comparacoes: " << mediaComparacoes.at(i) / (loops * 1.0) << endl;

            arquivo << "-------------------------------------" << endl;
        }

        arquivo.close();
    }
}