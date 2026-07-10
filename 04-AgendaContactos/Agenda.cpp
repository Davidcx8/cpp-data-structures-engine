#include "Agenda.h"
#include <fstream>
#include <string>
#include <sstream>

#define NOMBRE_ARCHIVO "contactos.txt"

Agenda::Agenda(): _primer(NULL), _ultimo(NULL)
{
}

void Agenda::Agregar(Contacto* contacto)
{
    if (_primer == NULL) {
        _primer = contacto;
        _ultimo = contacto;
        return;
    }
    _ultimo->SetSiguiente(contacto);
    _ultimo = contacto;
}

bool Agenda::Eliminar(int indice)
{
    if (_primer == NULL) return false;

    if (indice == 0) {
        Contacto* victima = _primer;
        _primer = _primer->GetSiguiente();
        if (_primer == NULL) _ultimo = NULL;
        delete victima;
        return true;
    }

    Contacto* actual = _primer;
    for (int i = 0; i < indice - 1; i++) {
        actual = actual->GetSiguiente();
        if (actual == NULL) return false;
    }

    if (actual->GetSiguiente() == NULL) return false;

    Contacto* victima = actual->GetSiguiente();
    actual->SetSiguiente(victima->GetSiguiente());

    if (victima == _ultimo) _ultimo = actual;

    delete victima;
    return true;
}

bool Agenda::Modificar(int indice, std::string nombre, std::string telefono)
{
    Contacto* actual = _primer;
    for (int i = 0; actual != NULL && i < indice; i++) {
        actual = actual->GetSiguiente();
    }
    if (actual == NULL) return false;

    actual->SetNombre(nombre);
    actual->SetTelefono(telefono);
    return true;
}

void Agenda::Cargar()
{
    std::ifstream lector(NOMBRE_ARCHIVO);
    if (!lector.is_open()) return;

    std::string linea;
    std::string nombre, telefono;

    while (std::getline(lector, linea)) {
        if (linea != "[Contacto]") continue;

        if (!std::getline(lector, linea)) break;
        if (linea.rfind("nombre=", 0) == 0) nombre = linea.substr(7);

        if (!std::getline(lector, linea)) break;
        if (linea.rfind("telefono=", 0) == 0) telefono = linea.substr(9);

        Contacto* c = new Contacto(nombre, telefono);

        if (_primer == NULL) {
            _primer = c;
            _ultimo = c;
        } else {
            _ultimo->SetSiguiente(c);
            _ultimo = c;
        }
    }
    lector.close();
}

void Agenda::Guardar()
{
    std::ofstream escritor(NOMBRE_ARCHIVO);
    if (!escritor.is_open()) return;

    Contacto* actual = _primer;
    while (actual != NULL) {
        escritor << "[Contacto]" << std::endl;
        escritor << "nombre=" << actual->GetNombre() << std::endl;
        escritor << "telefono=" << actual->GetTelefono() << std::endl;
        escritor << std::endl;
        actual = actual->GetSiguiente();
    }
    escritor.close();
}
