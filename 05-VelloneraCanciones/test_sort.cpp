#include "Vellonera.h"
#include <iostream>
#include <cstdlib>
using namespace std;

void Listar(Vellonera* v) {
    cout << "  Lista: ";
    Cancion* c = v->GetPrimera();
    while (c) {
        tiempo d = c->GetDuracion();
        cout << "[" << c->GetTitulo() << " " << d.minutos << ":" << d.segundos << "]";
        c = c->GetSiguiente();
    }
    cout << endl;

    Cancion* act = v->GetActual();
    if (act) {
        tiempo d = act->GetDuracion();
        cout << "  Actual: [" << act->GetTitulo() << " " << d.minutos << ":" << d.segundos << "]" << endl;
    } else {
        cout << "  Actual: NULL" << endl;
    }
}

int main() {
    // --- Test 1: Agregar ---
    cout << "=== AGREGAR 4 canciones ===" << endl;
    Vellonera v;
    tiempo t;
    t.minutos = 3; t.segundos = 0;   v.Agregar(new Cancion("A3", "X", t));
    t.minutos = 1; t.segundos = 30;  v.Agregar(new Cancion("B1", "X", t));
    t.minutos = 4; t.segundos = 15;  v.Agregar(new Cancion("C4", "X", t));
    t.minutos = 2; t.segundos = 0;   v.Agregar(new Cancion("D2", "X", t));
    Listar(&v);

    // --- Test 2: Siguiente/Anterior ---
    cout << "\n=== SIGUIENTE x2 (->B1, ->C4) ===" << endl;
    v.CancionSiguiente(); v.CancionSiguiente();
    Listar(&v);

    cout << "=== ANTERIOR (->B1) ===" << endl;
    v.CancionAnterior();
    Listar(&v);

    // --- Test 3: Repetir ---
    cout << "\n=== IR AL FINAL (->C4, ->D2) ===" << endl;
    v.CancionSiguiente(); v.CancionSiguiente();
    Listar(&v);

    cout << "=== SIGUIENTE (sin repetir) -> se queda ===" << endl;
    v.CancionSiguiente();
    Listar(&v);

    cout << "=== ACTIVAR REPETIR + SIGUIENTE (->A3) ===" << endl;
    v.SetRepetir(true);
    v.CancionSiguiente();
    Listar(&v);

    cout << "=== ANTERIOR (->D2) ===" << endl;
    v.CancionAnterior();
    Listar(&v);

    v.SetRepetir(false);

    // --- Test 4: ORDENAR ---
    cout << "\n=== ORDENAR (debe quedar B1 -> D2 -> A3 -> C4) ===" << endl;
    cout << "  Actual antes: ";
    Cancion* act = v.GetActual();
    if (act) cout << act->GetTitulo() << endl;
    else cout << "NULL" << endl;

    v.OrdenarCanciones();
    Listar(&v);

    // Verificar orden ascendente
    cout << "  Verificando orden ascendente..." << endl;
    Cancion* c = v.GetPrimera();
    int prev = -1;
    bool sorted = true;
    while (c && c->GetSiguiente()) {
        int curr = c->GetDuracion().GetTiempoTotal();
        int next = c->GetSiguiente()->GetDuracion().GetTiempoTotal();
        if (curr > next) {
            cout << "  ERROR: " << c->GetTitulo() << "(" << curr << "s) > "
                 << c->GetSiguiente()->GetTitulo() << "(" << next << "s)" << endl;
            sorted = false;
        }
        c = c->GetSiguiente();
    }
    if (sorted) cout << "  -> Orden CORRECTO" << endl;
    else        cout << "  -> Orden INCORRECTO" << endl;

    // Verificar enlace doble (anterior)
    cout << "  Verificando enlace doble..." << endl;
    c = v.GetPrimera();
    while (c->GetSiguiente()) {
        if (c->GetSiguiente()->GetAnterior() != c) {
            cout << "  ERROR: enlace anterior roto entre " << c->GetTitulo()
                 << " y " << c->GetSiguiente()->GetTitulo() << endl;
            sorted = false;
        }
        c = c->GetSiguiente();
    }
    if (sorted) cout << "  -> Enlace doble CORRECTO" << endl;

    // Verificar que _actual se preservó
    act = v.GetActual();
    if (act) cout << "  Actual despues: " << act->GetTitulo() << endl;

    // --- Test 5: Eliminar ---
    cout << "\n=== ELIMINAR indice 0 (primera) ===" << endl;
    bool ok = v.Eliminar(0);
    cout << "  Resultado: " << (ok ? "true" : "false") << endl;
    Listar(&v);

    cout << "=== ELIMINAR indice invalido 99 ===" << endl;
    ok = v.Eliminar(99);
    cout << "  Resultado: " << (ok ? "true" : "false") << " (debe ser false)" << endl;

    cout << "\n=== FIN: TODOS LOS TEST COMPLETADOS ===" << endl;
    return 0;
}
