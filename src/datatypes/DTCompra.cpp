#include "./DTCompra.h"

//implementacion constructor
DTCompra::DTCompra(std::string cliente, Date fechaCompra, std::set<DTProducto> productos) {
    this->cliente = cliente;
    this->fechaCompra = fechaCompra;
    this->productos = productos;
}

//implementacion getters
std::string DTCompra::getCliente() {
    return this->cliente;
}

Date DTCompra::getFechaCompra() {
    return this->fechaCompra;
}

std::set<DTProducto> DTCompra::getProductos(){
    return this->productos;
}
