#include "../include/Promocion.h"
#include <algorithm>
#include <sstream>

//implementacion constructor
Promocion::Promocion(string nombre, int descuento, Date fechaVencimiento, string descripcion) {
    this->nombre = nombre;
    this->descuento = descuento;
    this->fechaVencimiento = fechaVencimiento;
    this->descripcion = descripcion;
}
//implementacion getters
string Promocion::getNombre(){
    return this->nombre;
}

int Promocion::getDescuento(){
    return this->descuento;
}

Date Promocion::getFechaVencimiento(){
    return this->fechaVencimiento;
}

string Promocion::getDescripcion(){
    return this->descripcion;
}

int Promocion::getCantMinima(Producto* prod){
    return productos[prod->getCodigo()].first;
}

//implementacion setters
void Promocion::setNombre(string nombre){
    this->nombre = nombre;
}

void Promocion::setDescuento(int descuento){
    this->descuento = descuento;
}

void Promocion::setFechaVencimiento(Date fechaVencimiento){
    this->fechaVencimiento = fechaVencimiento;

}

void Promocion::setDescripcion(string descripcion){
    this->descripcion = descripcion;
}

string Promocion::getNicknameVendedor(){
    return this->vendedor->getNickname();
}

set<Producto*> Promocion::getProductosPromocion(){
    set<Producto*> productos;
    for (pair< int , pair < int, Producto* > > cond: this->productos) {
        productos.insert(cond.second.second);
    }
    return productos;
}

void Promocion::setVendedor(Vendedor* vendedor){
    this->vendedor = vendedor;
}

void Promocion::agregarProducto(Producto* producto, int cantMinima){
    pair<int, Producto*> condProd ;
    condProd.first = cantMinima;
    condProd.second = producto;
    this->productos[producto->getCodigo()] = condProd;
}

string Promocion::toString(){
    stringstream ss;
    ss << "Promocion: " << this->nombre << endl;
    ss << this->fechaVencimiento.toString() << endl;
    ss << this->descripcion << endl;

    return ss.str();
}

bool Promocion::perteneceProducto(Producto* producto) {
    // Iterar a través del mapa de productos de la promoción
    for (std::pair<const int, std::pair<int, Producto *>> entry : productos) {
        // entry.first es el código del producto
        // entry.second es el par (cantidad mínima, puntero a Producto)
        Producto* productoEnPromocion = entry.second.second;
        
        // Comparar si el producto proporcionado es el mismo que el de la promoción
        if (productoEnPromocion->getCodigo() == producto->getCodigo()) {
            return true; 
        }
    }
    return false; 
}


//destructor
Promocion::~Promocion() {
    productos.clear(); //vaciar map de productos
}