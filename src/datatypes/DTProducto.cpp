#include "./DTProducto.h"

//implementacion constructor
DTProducto::DTProducto(int codigo, std::string nombre, int stock, float precio, std::string descripcion, Categoria categoria){
    this->codigo = codigo;
    this->nombre = nombre;
    this->stock = stock;
    this->precio = precio;
    this->descripcion = descripcion;
    this->categoria = categoria;
}

//implementacion getters
int DTProducto::getCodigo() const{
    return this->codigo;
}

std::string DTProducto::getNombre() const{
    return this->nombre;
}

int DTProducto::getStock() const{
    return this->stock;
}

float DTProducto::getPrecio() const {
    return this->precio; 
}


std::string DTProducto::getDescripcion() const{
    return this->descripcion;
}

Categoria DTProducto::getCategoria() const {
    return this->categoria;
}

void DTProducto::imprimirDTProducto() const{
    std::cout << "Código: " << codigo << ", Nombre: " << nombre
              << ", Stock: " << stock << ", Precio: $" << precio
              << ", Descripción: " << descripcion << ", Categoría: " << categoriaToString(categoria) << std::endl;
}
bool DTProducto::operator<(const DTProducto& other) const {
    return codigo < other.codigo;
}

bool DTProducto::operator=(const DTProducto& other) const {
    return codigo == other.codigo;
}
