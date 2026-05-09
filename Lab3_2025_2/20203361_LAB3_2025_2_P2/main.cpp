#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


struct Paquete {
    int id;
    int peso;
};

struct Camion {
    int id;
    int capacidadMaxima;
    int pesoActual;
    vector<Paquete> paquetes;
};

bool comparaPaquete(Paquete a, Paquete b) {
    return a.peso > b.peso;
}

bool comparaCamion(Camion a, Camion b) {
    if (a.capacidadMaxima ==b.capacidadMaxima) return a.id < b.id;
    return a.capacidadMaxima < b.capacidadMaxima;
}
bool comparaCamionID(Camion a, Camion b) {
    return a.id < b.id;
}
int main() {
    //MAYOR PESO MEJOR PAQUETE
    //Minimo peso mejor camion
    vector<Paquete> paquete{
        {1,150},
        {2,100},
        {3,180},
        {4,50},
        {5,120},
        {6,10}
    };

    vector<Camion> camiones{
        {1,250,0},
        {2,200,0},
        {3,200,0},
        {4,100,0},
        {5,300,0}
    };

    sort(paquete.begin(), paquete.end(), comparaPaquete);
    sort(camiones.begin(), camiones.end(), comparaCamion);

    //Entramos cada paquete
    for (int i = 0; i < paquete.size(); i++) {
        //Entramos cada camion :v
        for (int j = 0; j < camiones.size(); j++) {
            //Buscamos el camion donde pueda entrar
            if ((camiones[j].pesoActual+paquete[i].peso)<=camiones[j].capacidadMaxima) {
                camiones[j].paquetes.push_back(paquete[i]);
                camiones[j].pesoActual+=paquete[i].peso;
                break;
            }
        }
    }
    sort(camiones.begin(), camiones.end(), comparaCamionID);
    for (int i = 0; i < camiones.size(); i++) {
        cout <<"Camion "<<camiones[i].id <<" : ";
        for (int j = 0; j < camiones[i].paquetes.size(); j++) {
            cout << camiones[i].paquetes[j].id << " ";
        }
        if (camiones[i].paquetes.size()==0) {
            cout<< "Nada";
        }
        cout << endl;
    }


    return 0;
}
