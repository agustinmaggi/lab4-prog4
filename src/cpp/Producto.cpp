#include "../include/Producto.h"
#include <sstream>

//implementacion constructor
Producto::Producto(int codigo, string nombre, int stock, float precio, string descripcion, Categoria categoria){
    this->codigo = codigo;
    this->nombre = nombre;
    this->stock = stock;
    this->precio = precio;
    this->descripcion = descripcion;
    this->categoria = categoria;
}

//implementacion getters
int Producto::getCodigo(){
    return this->codigo;
}
string Producto::getNombre(){
    return this->nombre;
}

int Producto::getStock(){
    return this->stock;
}

float Producto::getPrecio(){
    return this->precio;
}

string Producto::getDescripcion(){
    return this->descripcion;
}

Categoria Producto::getCategoria(){
    return this->categoria;
}


//implementacion setters
void Producto::setCodigo(int codigo){
    this->codigo = codigo;
}

void Producto::setNombre(string nombre){
    this->nombre = nombre;
}

void Producto::setStock(int stock){
    this->stock = stock;
}

void Producto::setPrecio(float precio){
    this->precio = precio;
}

void Producto::setDescripcion(string descripcion){
    this->descripcion = descripcion;
}

void Producto::setCategoria(Categoria categoria){
    this->categoria = categoria;
}

string Producto::toString(){
    return "Codigo: " + to_string(this->codigo) + " Nombre: " + this->nombre;
}

void Producto::imprimirDatosProducto() const{
    std::cout << "Código: " << codigo << ", Nombre: " << nombre
              << ", Stock: " << stock << ", Precio: $" << precio
              << ", Descripción: " << descripcion << ", Categoría: " << categoriaToString(categoria) << std::endl;
}

bool Producto::operator=(const Producto& other) const {
    return codigo == other.codigo;
}

const map<int, Comentario*>& Producto::getComentarios(){
    return this->comentarios;

}

Comentario* Producto::getComentario(int id){
    return this->comentarios[id];
}

void Producto::crearLinkComentario(Comentario* comentario){
    this->comentarios[ comentario->getId() ] = comentario;
}

void Producto::eliminarLinkComentario(int idComentario){
    this->comentarios.erase(idComentario);
}
void Producto::asociarVendedor(Vendedor* vendedor){
    this->vendedor = vendedor;
}

Vendedor* Producto::getVendedor(){
    return this->vendedor;
}
//destructor
Producto::~Producto(){
    for (pair<int, Comentario*> it : this->comentarios) {
        delete it.second; //eliminar el objeto Cliente apuntado por el iterador
    }
    comentarios.clear(); //limpiar el map después de eliminar los elementos
}