#include "Pila.h"

static Elemento* ExtraerUltimoRecursivo(Elemento* actual)
{
    if (actual == NULL) return NULL;
    if (actual->GetSiguiente() == NULL) return actual;

    Elemento* extraido = ExtraerUltimoRecursivo(actual->GetSiguiente());
    if (extraido == actual->GetSiguiente())
        actual->SetSiguiente(NULL);

    return extraido;
}

Pila::Pila(): _ultimo(NULL)
{
}

void Pila::Agregar(Elemento* elemento)
{
    if (_ultimo == NULL)
    {
        _ultimo = elemento;
        return;
    }
    Elemento* actual = _ultimo;
    while (actual->GetSiguiente() != NULL)
        actual = actual->GetSiguiente();
    actual->SetSiguiente(elemento);
}

Elemento* Pila::Extraer()
{
    Elemento* extraido = ExtraerUltimoRecursivo(_ultimo);
    if (extraido == _ultimo)
        _ultimo = NULL;
    return extraido;
}
