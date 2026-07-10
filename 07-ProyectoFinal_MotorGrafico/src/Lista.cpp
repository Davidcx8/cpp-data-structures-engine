#include "Lista.h"

Lista::Lista(): _primer(NULL) , _ultimo(NULL)
{

}

void Lista::agregar(Elemento* elemento)
{
    if (_primer == NULL) {
        _primer = elemento;
        _ultimo = elemento;
    } else {
        _ultimo->setSiguiente(elemento);
        _ultimo = elemento;
    }
    elemento->setSiguiente(NULL);
}

bool Lista::eliminar(int indice)
{
    if (_primer == NULL || indice < 0) {
        return false;
    }

    if (indice == 0) {
        Elemento* temp = _primer;
        _primer = _primer->getSiguiente();
        if (_primer == NULL) {
            _ultimo = NULL;
        }
        delete temp;
        return true;
    }

    Elemento* actual = _primer;
    Elemento* anterior = NULL;
    int pos = 0;

    while (actual != NULL && pos < indice) {
        anterior = actual;
        actual = actual->getSiguiente();
        pos++;
    }

    if (actual == NULL) {
        return false;
    }

    anterior->setSiguiente(actual->getSiguiente());
    
    if (actual == _ultimo) {
        _ultimo = anterior;
    }

    delete actual;
    return true;
}
