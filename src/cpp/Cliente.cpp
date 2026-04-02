#include "../include/Cliente.h"


Cliente::Cliente(DTUsuario usuario, DTDireccion direccion, string ciudadResidencia)
    : Usuario(usuario) {
        this->direccion = direccion;
        this->ciudadResidencia = ciudadResidencia;
    }

void Cliente::setDireccion(DTDireccion direccion){
    this->direccion = direccion;
}

DTDireccion Cliente::getDireccion(){
    return this->direccion;
}

void Cliente::setCiudadResidencia(string ciudadResidencia){
    this->ciudadResidencia = ciudadResidencia;
}

string Cliente::getCiudadResidencia(){
    return this->ciudadResidencia;
}

set<Notificacion*>& Cliente::getNotificaciones(){
    return this->notificaciones;
}

void Cliente::eliminarNotificaciones(){
    for(Notificacion* notif : this->notificaciones) 
        delete notif;
    this->notificaciones.clear();
}

void Cliente::notificar(Promocion* promocion){
    Notificacion* notificacion = new Notificacion(promocion);
    this->notificaciones.insert(notificacion);
}

Cliente::~Cliente(){
    this->eliminarNotificaciones();
}