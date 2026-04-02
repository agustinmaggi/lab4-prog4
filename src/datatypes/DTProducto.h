#ifndef DTPRODUCTO
#define DTPRODUCTO

#include <iostream>
#include <set>
#include "../datatypes/Categoria.h"

class DTProducto {
    private:
        int codigo;
        std::string nombre;
        int stock;
        float precio;
        std::string descripcion;
        Categoria categoria;
        
        
    public:
        //constructor
        DTProducto(int codigo, std::string nombre, int stock, float precio, std::string descripcion, Categoria categoria);
        
        //getters
        int getCodigo() const;
        std::string getNombre() const;
        int getStock() const;
        float getPrecio() const;
        std::string getDescripcion() const;
        Categoria getCategoria() const;
        void imprimirDTProducto() const;

        bool operator<(const DTProducto& other) const;
        bool operator=(const DTProducto& other) const ;
};

#endif