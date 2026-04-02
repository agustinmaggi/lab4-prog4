#include "../include/Compra.h"

//implementacion constructor
Compra::Compra(Date fechaCompra) {
    this->fechaCompra = fechaCompra;
}

//implementacion getters
Date Compra::getFechaCompra() {
    return this->fechaCompra;
}

std::set<Envio*> Compra::getEnvios() {
    return this->envios;
}

std::set<Producto*> Compra::getProductosCompra() {
    std::set<Producto*> productosSet;
    for (std::pair<Producto*, int> item : this->productos) {
        productosSet.insert(item.first);
    }
    return productosSet;
}

Cliente* Compra::getComprador() {
    return this->comprador;
}

//implementacion setters
void Compra::asociarComprador(Cliente* c) {
    this->comprador = c;
}

void Compra::setMontoFinal( float monto) {
    this->montoFinal = monto;
}

//implementacion operaciones
float Compra::getMontoFinal() {
    return this->montoFinal;
}

int Compra::getCantidadProd(Producto* producto) {
    auto it = this->productos.find(producto);
    if (it != this->productos.end()) {
        return it->second; // Devuelve la cantidad del producto
    } else {
        return 0; // El producto no está en la compra
    }
}


void Compra::agregarEnvio(Envio* env) {
    this->envios.insert(env);
    this->productos.emplace(env->getProducto(), env->getCantProd());
}

void Compra::setFechaActual(Date fecha) {
    this->fechaCompra = fecha;
}

bool Compra::productoPertenece(Producto* producto){
    return (this->productos.find(producto) != this->productos.end());
}

//implementacion destructor
Compra::~Compra() {
    for (Envio* it : this->envios) {
        delete it;
    }
    this->envios.clear();
    this->productos.clear();
}


const set<Compra*>& Cliente::getCompras(){
    return this->compras;
}

void Cliente::asociarCompra(Compra* compra){
    this->compras.insert(compra);
}