#include <iostream>
#include <vector>
#include <algorithm>

#define MAX 8


using namespace std;

struct Nodo {
    int punto;
    int distancia;
};

bool comparandoAMiVecino(Nodo nodo1, Nodo nodo2) {
    return nodo1.distancia<nodo2.distancia;
}
int rutamin(int ini,int fin,int mapa[][MAX]) {
    vector<bool> vecinosVisitados(MAX,false);

    int recorrido=0;
    //Arrancamos de la ciudad inicial
    int ciudad=ini;
    while (true) {
        //Ahora vamos a marcar la ciudad como visitada
        vecinosVisitados[ciudad]=true;
        //Ahora si llegamos al final ya no hacemos nada
        if (ciudad == fin)break;

        //No estamos en el final por lo que buscamos los vecinos de esta ciudad
        vector<Nodo> vecinos;
        Nodo nodo;
        for (int i=0;i<MAX;i++) {
            if (mapa[ciudad][i]!=0) {
                nodo.punto=i;
                nodo.distancia=mapa[ciudad][i];
                vecinos.push_back(nodo);
            }
        }
        //La ciudad tiene vecinos?
        //1. nO TIENE :C
        if (vecinos.empty()) {
            cout<<"No existe solución :v"<<endl;
            return 0;
        }
        //2. Si tiene :D
        if (!vecinos.empty()) {
            //Cual es el vecino mas cercano???
            sort(vecinos.begin(),vecinos.end(),comparandoAMiVecino);
            //Ahora... antes de ir al vecino más cercano nos preguntamos hemos ido a este vecino antes??
            if (vecinosVisitados[vecinos[0].punto] == true) {
                cout << "Alto aca loco caimos a un bucle sin salida :v" << endl;
                return 0; // ya fue el programa :v
            }
            //Vamos al vecino mas cercano :v
            ciudad=vecinos[0].punto;
            //Sumamos más recorrido
            recorrido+=vecinos[0].distancia;
        }
    }
    return recorrido;
}

int main() {
    int mapa[][8] {{0,4,5,6,0,0,0,0},
                    {0,0,0,0,2,0,0,0},
                    {0,0,0,0,0,0,0,3},
                    {0,0,0,0,0,3,0,0},
                    {0,0,0,0,0,0,10,0},
                    {0,0,0,0,0,0,2,0},
                    {0,0,0,0,0,0,0,0},
                    {0,0,0,0,0,0,0,0}};

    cout << rutamin(3,6,mapa) << endl;

    return 0;
}
