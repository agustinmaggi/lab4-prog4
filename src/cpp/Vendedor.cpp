#include "../include/Vendedor.h"


Vendedor::Vendedor(DTUsuario usuario,string RUT)
: Usuario(usuario){
        this->RUT = RUT;
}

void Vendedor::setRUT(string RUT){
    this->RUT = RUT;
}

string Vendedor::getRUT(){
    return this->RUT;
}

const map<int, Producto*>& Vendedor::getProductos(){
    return this->productos;
}

set<Envio*> Vendedor::getEnvios(){
    return this->envios;
}

set<Producto*> Vendedor::getNoEnviados(){
    set<Producto*> noEnviados;

    for(Envio* envio : this->envios)
        if(!envio->getEnviado())
            noEnviados.insert(envio->getProducto());

    return noEnviados;
}

void Vendedor::asociarProducto(Producto* producto){
    this->productos[ producto->getCodigo() ] = producto;
}

const map<string, Promocion*>& Vendedor::getPromociones(){
    return this->promociones;
}

void Vendedor::asociarPromocion(Promocion* promocion){
    this->promociones[ promocion->getNombre() ] = promocion;
}

bool Vendedor::esSuscriptor(string nickname){
    return (this->suscriptores[ nickname ] != nullptr);
}

const map<string, IObserver*>& Vendedor::getObservers(){
    return this->suscriptores;
}

void Vendedor::agregarSuscriptor(string nickname, IObserver* suscriptor){
    this->suscriptores[ nickname ] = suscriptor;
}

void Vendedor::eliminarSuscriptor(string nickname){
    this->suscriptores.erase(nickname);
}

void Vendedor::notificarSuscriptores(Promocion* promocion){
    for (pair<string, IObserver*> suscriptor : this->suscriptores){
        suscriptor.second->notificar(promocion);
    }
}

void Vendedor::agregarEnvio(Envio* envio){
    this->envios.insert(envio);
}

Vendedor::~Vendedor(){
    productos.clear();
    promociones.clear();
    envios.clear();
    suscriptores.clear();
}
