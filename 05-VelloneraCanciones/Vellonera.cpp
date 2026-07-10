#include "Vellonera.h"
#include <fstream>
#include <string>
#include <vector>
#include <iostream>

using namespace std;

Vellonera::Vellonera(): _repetir(false), _primera(NULL), _ultima(NULL), _actual(NULL)
{
}

void Vellonera::Agregar(Cancion* cancion)
{
    if (_primera == NULL) {
        _primera = _ultima = _actual = cancion;
        cancion->SetSiguiente(NULL);
        cancion->SetAnterior(NULL);
        return;
    }
    _ultima->SetSiguiente(cancion);
    cancion->SetAnterior(_ultima);
    cancion->SetSiguiente(NULL);
    _ultima = cancion;
}

// ---- Merge Sort para lista doblemente enlazada ----

// Divide la lista en dos mitades. Retorna la cabeza de la segunda mitad.
static Cancion* Dividir(Cancion* cabeza)
{
    Cancion* rapido = cabeza;
    Cancion* lento  = cabeza;

    while (rapido->GetSiguiente() != NULL &&
           rapido->GetSiguiente()->GetSiguiente() != NULL)
    {
        rapido = rapido->GetSiguiente()->GetSiguiente();
        lento  = lento->GetSiguiente();
    }

    Cancion* mitad = lento->GetSiguiente();
    if (mitad != NULL) mitad->SetAnterior(NULL);
    lento->SetSiguiente(NULL);
    return mitad;
}

// Fusiona dos listas ordenadas en una sola.
static Cancion* Fusionar(Cancion* a, Cancion* b)
{
    if (a == NULL) return b;
    if (b == NULL) return a;

    if (a->GetDuracion().GetTiempoTotal() < b->GetDuracion().GetTiempoTotal()) {
        a->SetSiguiente(Fusionar(a->GetSiguiente(), b));
        if (a->GetSiguiente() != NULL)
            a->GetSiguiente()->SetAnterior(a);
        a->SetAnterior(NULL);
        return a;
    } else {
        b->SetSiguiente(Fusionar(a, b->GetSiguiente()));
        if (b->GetSiguiente() != NULL)
            b->GetSiguiente()->SetAnterior(b);
        b->SetAnterior(NULL);
        return b;
    }
}

static Cancion* MergeSort(Cancion* cabeza)
{
    if (cabeza == NULL || cabeza->GetSiguiente() == NULL)
        return cabeza;

    Cancion* mitad  = Dividir(cabeza);
    Cancion* izq    = MergeSort(cabeza);
    Cancion* der    = MergeSort(mitad);
    return Fusionar(izq, der);
}

void Vellonera::OrdenarCanciones()
{
    if (_primera == NULL || _primera->GetSiguiente() == NULL)
        return;

    Cancion* objetivo = _actual;   // preservamos la canción en reproducción
    _primera = MergeSort(_primera);

    // Recalcular _ultima
    _ultima = _primera;
    while (_ultima->GetSiguiente() != NULL)
        _ultima = _ultima->GetSiguiente();

    // Restaurar _actual (sigue apuntando al mismo objeto Cancion)
    if (objetivo != NULL) _actual = objetivo;
}

void Vellonera::CancionSiguiente()
{
    if (_actual == NULL) return;

    if (_actual->GetSiguiente() != NULL)
        _actual = _actual->GetSiguiente();
    else if (_repetir)
        _actual = _primera;
}

void Vellonera::CancionAnterior()
{
    if (_actual == NULL) return;

    if (_actual->GetAnterior() != NULL)
        _actual = _actual->GetAnterior();
    else if (_repetir)
        _actual = _ultima;
}

bool Vellonera::Eliminar(int indice)
{
    if (_primera == NULL || indice < 0) return false;

    Cancion* objetivo = _primera;
    for (int i = 0; objetivo != NULL && i < indice; i++)
        objetivo = objetivo->GetSiguiente();

    if (objetivo == NULL) return false;

    // Ajustar punteros de los vecinos
    if (objetivo->GetAnterior() != NULL)
        objetivo->GetAnterior()->SetSiguiente(objetivo->GetSiguiente());
    else
        _primera = objetivo->GetSiguiente();

    if (objetivo->GetSiguiente() != NULL)
        objetivo->GetSiguiente()->SetAnterior(objetivo->GetAnterior());
    else
        _ultima = objetivo->GetAnterior();

    // Si borramos la canción actual, mover _actual a un vecino
    if (_actual == objetivo) {
        if (objetivo->GetSiguiente() != NULL)
            _actual = objetivo->GetSiguiente();
        else if (objetivo->GetAnterior() != NULL)
            _actual = objetivo->GetAnterior();
        else
            _actual = NULL;
    }

    delete objetivo;
    return true;
}
