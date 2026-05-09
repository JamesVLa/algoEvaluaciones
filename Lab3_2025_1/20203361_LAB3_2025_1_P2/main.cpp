#include <algorithm>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Orden {
    int id;
    char tipo;
    int peso;
    int tiempo;
};

struct Lavadora {
    int id;
    int tiempoAcumulado = 0;
    vector<Orden> ordenesAsignadas;
};

bool compararPorTiempoAcumulado(Lavadora a, Lavadora b) {
    if (a.tiempoAcumulado == b.tiempoAcumulado) {
        return a.id < b.id;
    }
    return a.tiempoAcumulado < b.tiempoAcumulado;
}

bool compararPorId(Lavadora a, Lavadora b) {
    return a.id < b.id;
}

int main() {
    // Ingresamos los datos
    vector<int> pesos = {10,10,8,15,9,11,12,15,6,10,8,15,11,7,7,8,9,11,12,15};
    vector<char> tipos = {'L','L','S','L','S','S','L','S','L','S','L','S','L','L','L','S','S','L','S','L'};

    vector<Orden> ordenes;
    // Inicializamos las Ordenes
    for (int i = 0; i < pesos.size(); i++) {
        Orden nuevaOrden{};
        nuevaOrden.id = i + 1;
        nuevaOrden.tipo = tipos[i];
        nuevaOrden.peso = pesos[i];
        if (tipos[i] == 'L') {
            nuevaOrden.tiempo = pesos[i] * 4;
        } else if (tipos[i] == 'S') {
            nuevaOrden.tiempo = pesos[i] * 2;
        }
        ordenes.push_back(nuevaOrden);
    }

    // Inicializamos Lavadoras

    vector<Lavadora> lavadoras(5);
    for (int i = 0; i < 5; i++) {
        lavadoras[i].id = i + 1;
    }

    //Ordenamos tal como ha llegado sin ordenarlos

    for (Orden orden : ordenes) {
        //Buscamos la lavadora que esta disponible
        sort(lavadoras.begin(),lavadoras.end(),compararPorTiempoAcumulado);
        //Lo asignamos a la lavadora ganadora
        lavadoras[0].ordenesAsignadas.push_back(orden);
        lavadoras[0].tiempoAcumulado += orden.tiempo;
    }

    sort(lavadoras.begin(),lavadoras.end(),compararPorId);
    //Mostramos RESULTADOS
    cout << "Asignacion de Ordenes Por Lavadora"<<endl;
    cout <<"-----------------"<<endl;
    for (Lavadora lavadora : lavadoras) {
        cout << "LAVADORA " << lavadora.id << " (Tiempo total: " << lavadora.tiempoAcumulado << " min):"<<endl;
        for (Orden ord : lavadora.ordenesAsignadas) {
            string accion = (ord.tipo == 'L') ? "Lavar" : "Secar";
            cout << "Orden " << ord.id <<": " << accion << " " << ord.peso
                 << "kg (" << ord.tiempo << " min)"<<endl;
        }
        cout << endl;
        cout <<"-----------------"<<endl;
    }

    return 0;
}