#include <iostream>
#include <vector>
#include <random>
#include <numeric>
#include <algorithm>
#pragma once
using namespace std;

bool estaOrdenado(vector<int> vetor){
    for(int i = 0; i < vetor.size() - 2; i++){
        if(vetor.at(i) > vetor.at(i+1))
            return false;
    }
    return true;
}

bool checaValor(vector<int> vetor, int X){
    for(int i = 0; i < vetor.size(); i++){
        if(vetor.at(i) == X)
            return false;
    }
    return true;
}

void geraVetorAleatorio(vector<int> &vetor, int N, int seed){
    /* O random_device vai gerar um número aleatório com base em informações da máquina que está sendo executada, 
    que por sua vez será utilizado como seed para o algoritmo Mersenne Twister gerar uma sequencia de números aleatórios
    entre 0 e ≃ 4 4.2 bilhões. O distribuidor na linha seguinte utiliza o resto de uma divisão do número seguinte dessa 
    sequência por ((valor máximo - valor mínimo) + 1). */
   
    /*O valor estático era para prezar o desempenho do algoritmo, mas tirei pra poder garantir que vou
    utilizar os mesmos valores na análise de desempenho dos algoritmos de ordenação.
    static mt19937 gen(random_device{}()); */
    
    mt19937 gen(seed);
    uniform_int_distribution<int> dist(1, N);
    
    for(int i = 0; i < N; i++){
        int valor;
        valor = dist(gen);
        // do{
        // }while(!checaValor(vetor, valor));

        vetor.push_back(valor);
    }
}

void geraVetorCrescente(vector<int> &vetor, int N){
    for(int i = 1; i <= N; i++){
        vetor.push_back(i);
    }
}

void inverteVetor(vector<int> &vetor, int N){
    int contFinal = N - 1; 

    geraVetorCrescente(vetor, N);

    for(int i = 0; i < vetor.size()/2; i++){
        swap(vetor.at(i), vetor.at(contFinal));
        contFinal--;
    }
}

void geraVetorQuaseOrdenado(vector<int> &vetor, int N, int seed){
    geraVetorCrescente(vetor, N);

    int quantidadeTrocas = N/10; //Aproximadamente 20% do vetor estará desordenado (10 trocas = 20 posições afetadas)

    mt19937 gen(seed); 
    uniform_int_distribution<int> dist(0, N-1);


    for(int i = 0; i < quantidadeTrocas; i++){
        swap(vetor.at(dist(gen)), vetor.at(dist(gen)));
    }
}

void geraVetorRepetido(vector<int>&vetor, int N, int seed){
    mt19937 gen(seed); 
    uniform_int_distribution<int> dist(1, N/5);//Dividir o valor de N por 5 diminui a faixa de números possíveis de serem sorteados em 80%

    for(int i = 0; i < N; i++){
        vetor.push_back(dist(gen));
    }
}