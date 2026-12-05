#include <iostream>
#include <vector>
#include "base.h"
using namespace std;

int main(){
    vector<int> vetor;
    int N;

    cout<<"Digite o valor de N: ";
    cin>>N;

    geraVetorAleatorio(vetor, N);

    for(int i = 0; i < N; i++){
        if(i > 1 && i % 50 == 0)
            cout<<endl;
        cout<<vetor.at(i)<<" ";
    }
}
