#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Node {
    int paquete;
    int ganancia;
    int peso;
};

bool comparaPaquetes(const Node& a, const Node& b) {
    double r1 = (double)a.ganancia/a.peso;
    double r2 = (double)b.ganancia/b.peso;
    if (r1==r2) {
        return a.peso<b.peso;
    }

    return r1>r2;
};

void resolver(vector<Node> paquetes, int pesoMaximo) {
    int pesoActual=0;
    int gananciaActual=0;

    sort(paquetes.begin(), paquetes.end(), comparaPaquetes);

    for (int i=0; i<paquetes.size(); i++) {
        if (pesoActual+paquetes[i].peso<=pesoMaximo) {
            pesoActual+=paquetes[i].peso;
            gananciaActual+=paquetes[i].ganancia;
        }
    }

    cout<<"Solucion empleando un algoritmo heruistico voraz:"<<endl;
    cout<<"Peso sobrante en el contenedor: "<<pesoMaximo-pesoActual<<" Tn"<<endl;
    cout<<"Ganancia de la exportacion: "<<gananciaActual<<" en miles de dolares"<<endl;
}
int main() {
    //Inicializamos paquetes
    vector<Node> paquete1{
        {1,10,2},
        {2,15,3},
        {3,10,5},
        {4,24,12},
        {5,8,2}
    };

    vector<Node> paquete2{
            {1,10,2},
            {2,15,3},
            {3,10,5},
            {4,14,12},
            {5,8,2},
        {6,5,5}
    };

    int pesoMaximo=16;
    resolver(paquete1, pesoMaximo);

    return 0;
}