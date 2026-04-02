#include "../include/Envio.h"

//implementacion constructor
Envio::Envio(bool enviado, int cantProd) {
    this->enviado = enviado;
    this->cantProd = cantProd;
}

//implementacion getters
Producto* Envio::getProducto() {
    return this->prod;
}

int Envio::getCantProd() {
    return this->cantProd;
}

bool Envio::getEnviado() {
    return this->enviado;
}

//implementacion setters
void Envio::setProducto(Producto* p) {
    this->prod = p;
}

void Envio::setCantProd(int cant) {
    this->cantProd = cant;
}

void Envio::setEnviado(bool state) {
    this->enviado = state;
}

//implementacion destructor
Envio::~Envio() {
    this->getProducto()->getVendedor()->getEnvios().erase(this);
    this->getProducto()->setStock(this->getProducto()->getStock() + this->getCantProd());
    this->setProducto(nullptr);
}
