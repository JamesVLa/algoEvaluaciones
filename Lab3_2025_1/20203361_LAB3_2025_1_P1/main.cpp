#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Disco {
    int id;
    int velocidadAcumulada=0;
    vector<int> tablasAsignadas;
};

struct Tabla {
    int id;
    int velocidad;
};
bool compararTablasVelocidad(Tabla a, Tabla b) {
    if (a.velocidad == b.velocidad) {
        return a.id < b.id;
    }
    return a.velocidad > b.velocidad;
}
bool compararDiscoVelocidad(Disco a, Disco b) {
    if (a.velocidadAcumulada == b.velocidadAcumulada) {
        return a.id < b.id;
    }
    return a.velocidadAcumulada > b.velocidadAcumulada;
}

bool compararDiscoId(Disco a, Disco b) {
    return a.id < b.id;
}
int main() {
    //Inicializamos Valores

    vector<int> valoresTablas={150,100,180,50,120,10};
    vector <int> valoresDisco={250,200,200,100};

    //Pones el vector
    vector<Tabla> tablas={valoresTablas.size(),{0,0},};
    vector<Disco> discos={valoresDisco.size(),{0,0}};

    //Llenamos la tabla
    for(int i=0;i<discos.size();i++) {
        discos[i].id=i+1;
        discos[i].velocidadAcumulada=valoresDisco[i];
    }

    for(int i=0;i<tablas.size();i++) {
        tablas[i].id=i+1;
        tablas[i].velocidad=valoresTablas[i];
    }
    //Ordenamos las velocidades
    sort(tablas.begin(), tablas.end(),compararTablasVelocidad);

    //Resolvemos
    for (Tabla AsignacionTabla: tablas) {
        //buscamos el Disco con mayor cantidad
        sort(discos.begin(), discos.end(),compararDiscoVelocidad);
        //Asignamos al disco
        discos[0].velocidadAcumulada-=AsignacionTabla.velocidad;
        discos[0].tablasAsignadas.push_back(AsignacionTabla.id);
    }
    sort(discos.begin(), discos.end(),compararDiscoId);

    //Mostramos resultado

    for(int i=0;i<discos.size();i++) {
        cout<<discos[i].id << ": ";

        for(int j=0;j<discos[i].tablasAsignadas.size();j++) {
            cout<<discos[i].tablasAsignadas[j]<<" ";
        }
        cout<<endl;
    }

    return 0;
}