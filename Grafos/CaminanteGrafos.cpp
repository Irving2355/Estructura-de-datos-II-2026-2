#include <algorithm>
#include <array>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

using Pos = std::pair<int, int>;  // {fila, columna}
// Cada string representa una fila y cada caracter, una casilla.
using Mapa = std::vector<std::string>;

// Cada celda libre es un vertice; las celdas vecinas son conexiones.
// array tiene longitud fija: cuatro posibles desplazamientos.
const std::array<Pos, 4> DIRECCIONES = {
    Pos{-1, 0}, Pos{1, 0}, Pos{0, -1}, Pos{0, 1}
};

bool transitable(const Mapa& mapa, Pos p, bool puertaAbierta) {
    int f = p.first;
    int c = p.second;
    if (f < 0 || f >= static_cast<int>(mapa.size())) return false;
    if (c < 0 || c >= static_cast<int>(mapa[f].size())) return false;

    char casilla = mapa[f][c];
    return casilla != '#' && (casilla != 'D' || puertaAbierta);
}

std::vector<Pos> caminoBFS(const Mapa& mapa, Pos origen,
                          Pos destino, bool puertaAbierta) {
    int filas = static_cast<int>(mapa.size());
    int columnas = static_cast<int>(mapa[0].size());
    // No construimos aristas: calculamos vecinos cuando los necesitamos.
    std::vector<std::vector<bool>> visitado(
        filas, std::vector<bool>(columnas, false));
    std::vector<std::vector<Pos>> padre(
        filas, std::vector<Pos>(columnas, Pos{-1, -1}));
    std::queue<Pos> pendientes;

    pendientes.push(origen);
    visitado[origen.first][origen.second] = true;

    while (!pendientes.empty()) {
        Pos actual = pendientes.front();
        pendientes.pop();
        if (actual == destino) break;

        for (const Pos& paso : DIRECCIONES) {
            Pos siguiente{actual.first + paso.first,
                          actual.second + paso.second};
            if (!transitable(mapa, siguiente, puertaAbierta)) continue;
            if (visitado[siguiente.first][siguiente.second]) continue;

            visitado[siguiente.first][siguiente.second] = true;
            padre[siguiente.first][siguiente.second] = actual;
            pendientes.push(siguiente);
        }
    }

    // Si BFS no marco el destino, no hay camino disponible.
    if (!visitado[destino.first][destino.second]) return {};

    std::vector<Pos> ruta;
    for (Pos p = destino; p != Pos{-1, -1};
         p = padre[p.first][p.second]) {
        ruta.push_back(p);
    }
    std::reverse(ruta.begin(), ruta.end());
    return ruta;
}

void mostrar(const Mapa& mapa, Pos jugador, Pos enemigo,
             bool puertaAbierta, int turno) {
    // Copiar evita modificar el escenario original solo por imprimirlo.
    Mapa vista = mapa;
    if (puertaAbierta) {
        for (std::string& fila : vista) {
            std::replace(fila.begin(), fila.end(), 'D', '/');
        }
    }
    vista[jugador.first][jugador.second] = 'P';
    vista[enemigo.first][enemigo.second] = 'E';

    std::cout << "\nTurno " << turno << " | Puerta: "
              << (puertaAbierta ? "ABIERTA" : "CERRADA") << '\n';
    for (const std::string& fila : vista) std::cout << fila << '\n';
    std::cout << "P=jugador E=enemigo X=salida D=cerrada /=abierta\n";
}

int main() {
    const Mapa mapa = {
        "###############",
        "#......#.....X#",
        "#.###..#..###.#",
        "#......D......#",
        "#.###..#..###.#",
        "#......#......#",
        "###############"
    };

    Pos jugador{1, 1};
    Pos enemigo{5, 13};
    const Pos salida{1, 13};
    bool puertaAbierta = false;
    int turno = 0;

    std::cout << "ESCAPE CON PERSECUCION\n";
    std::cout << "Usa w/a/s/d y Enter. Pulsa q para terminar.\n";
    std::cout << "La puerta cambia cada 3 movimientos validos.\n";

    while (true) {
        mostrar(mapa, jugador, enemigo, puertaAbierta, turno);
        std::cout << "Movimiento: ";
        char comando;
        if (!(std::cin >> comando) || comando == 'q') break;

        Pos paso{0, 0};
        if (comando == 'w') paso = {-1, 0};
        else if (comando == 's') paso = {1, 0};
        else if (comando == 'a') paso = {0, -1};
        else if (comando == 'd') paso = {0, 1};
        else {
            std::cout << "Comando no reconocido.\n";
            continue;
        }

        Pos siguiente{jugador.first + paso.first,
                      jugador.second + paso.second};
        // Una pared o una puerta cerrada impiden gastar el turno.
        if (!transitable(mapa, siguiente, puertaAbierta)) {
            std::cout << "Movimiento bloqueado.\n";
            continue;
        }

        jugador = siguiente;
        if (jugador == enemigo) {
            std::cout << "El enemigo te atrapo.\n";
            break;
        }
        if (jugador == salida) {
            std::cout << "Lograste escapar.\n";
            break;
        }

        ++turno;
        // Cada tercer movimiento valido se invierte el estado.
        if (turno % 3 == 0) puertaAbierta = !puertaAbierta;

        // El enemigo recalcula su ruta en cada turno.
        std::vector<Pos> ruta = caminoBFS(
            mapa, enemigo, jugador, puertaAbierta);
        // ruta[0] es la casilla actual; ruta[1] es el siguiente paso.
        if (ruta.size() >= 2) enemigo = ruta[1];

        if (enemigo == jugador) {
            mostrar(mapa, jugador, enemigo, puertaAbierta, turno);
            std::cout << "El enemigo te atrapo.\n";
            break;
        }
    }
}

//C:/user/juan/doc/img/img.jpgm Ruta absolota
// ..img/img.jpg Ruta relativa