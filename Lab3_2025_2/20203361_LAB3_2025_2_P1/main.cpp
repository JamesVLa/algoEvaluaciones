#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;
struct nodo {
    int idPais;
    string nombre;
    vector<int> idVecinos;
    int color=-1;
    int grado;
};

bool comparaPaies(const nodo &a, const nodo &b) {
    if (a.grado == b.grado) return a.idPais > b.idPais;
    return a.grado > b.grado;
}

void resolverColoreado(vector<nodo> &mapa) {
    for (int i = 0; i < mapa.size(); i++) {
        nodo &paisActual = mapa[i];
        //Colores prohibidos
        vector <int> prohibidos;

        //Revisamos colores que ya usaron sus vecinos :v
        for (int idVecino : paisActual.idVecinos) {
            for (int j = 0; j < mapa.size(); j++) {
                // Si el vecino ya tiene color, lo agregamos a prohibidos
                if (mapa[j].idPais == idVecino && mapa[j].color != -1) {
                    prohibidos.push_back(mapa[j].color);
                    break;
                }
            }
        }

        int colorCandidato = 0;

        bool estaProhibido = true;
        while (estaProhibido) {
            estaProhibido = false;
            for (int cp : prohibidos) {
                if (cp == colorCandidato) {
                    estaProhibido = true;
                    break;
                }
            }
            if (estaProhibido) {
                colorCandidato++; // Paso al siguiente color
            }
        }
        paisActual.color = colorCandidato;
    }

}

void imprimir(const vector<nodo> &mapa) {
    int maxCol = 0;
    for (const auto &p : mapa) if (p.color > maxCol) maxCol = p.color;

    cout << "Como resultado se debe arrojar colores = " << maxCol + 1 << " y ademas:" << endl;

    for (int c = 0; c <= maxCol; c++) {
        cout << "- Color " << c + 1 << ": ";
        bool primero = true;
        for (const auto &p : mapa) {
            if (p.color == c) {
                if (!primero) cout << ", ";
                cout << p.nombre;
                primero = false;
            }
        }
        cout << endl;
    }
}

int main() {
    // a ver cuales son los paises
    vector<string> nombres = {
        "Argentina", "Bolivia", "Brasil", "Chile", "Colombia", "Ecuador",
        "Guyana", "Paraguay", "Peru", "Surinam", "Uruguay", "Venezuela"
    };
    int cantidadPaises=nombres.size();
    //Ahora mi mapa de paises :v

    vector<nodo> mapa(cantidadPaises);

    //Le vamos poniendo su id y nombre :v
    for (int i = 0; i < cantidadPaises; i++) {
        mapa[i].idPais = i+1;
        mapa[i].nombre = nombres[i];
    }
    mapa[0].idVecinos = {4, 2, 8, 3, 11};
    mapa[1].idVecinos = {9, 3, 8, 1, 4};
    mapa[2].idVecinos = {11, 1, 8, 2, 9, 5, 12, 7, 10};
    mapa[3].idVecinos = {9, 2, 1};
    mapa[4].idVecinos = {12, 3, 9, 6};
    mapa[5].idVecinos = {5, 9};
    mapa[6].idVecinos = {12, 3, 10};
    mapa[7].idVecinos = {2, 3, 1};
    mapa[8].idVecinos = {6, 5, 3, 2, 4};
    mapa[9].idVecinos = {7, 3};
    mapa[10].idVecinos = {3, 1};
    mapa[11].idVecinos = {5, 3, 7};
    //vamos a colocar los vecinos :v

    //Ahora le colocamos su grado de vecinos a cada uno

    for (int i = 0; i < cantidadPaises; i++) {
        mapa[i].grado = mapa[i].idVecinos.size();
    }

    sort(mapa.begin(), mapa.end(), comparaPaies);
    resolverColoreado(mapa);
    imprimir(mapa);

    return 0;
}
