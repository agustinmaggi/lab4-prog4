#ifndef PRODUCTO
#define PRODUCTO

#include <iostream>
#include <set>
#include <map>
#include "../datatypes/Categoria.h"

using namespace std;

class Vendedor;
class Comentario;

class Producto {
    private:
        int codigo;
        string nombre;
        int stock;
        float precio;
        string descripcion;
        Categoria categoria;
        Vendedor* vendedor;
        map<int, Comentario*> comentarios;
    public:
        
        //constructor
        Producto(int codigo, string nombre, int stock, float precio, string descripcion, Categoria categoria);
        
        //getters
        int getCodigo();
        string getNombre();
        int getStock();
        float getPrecio();
        string getDescripcion();
        Categoria getCategoria();
        
        //setters
        void setCodigo(int codigo);
        void setNombre(string nombre);
        void setStock(int stock);
        void setPrecio(float precio);
        void setDescripcion(string descripcion);
        void setCategoria(Categoria categoria);

        string toString();

        //funciones
        bool operator=(const Producto& other) const ;
        void imprimirDatosProducto() const;
        void asociarVendedor(Vendedor* vendedor);
        Vendedor* getVendedor();
        const map<int, Comentario*>& getComentarios();
        Comentario* getComentario(int id);
        // Crea un link entre el usuario con el comentario pasado por referencia
        void crearLinkComentario(Comentario* comentario); 
        // Borra el link entre usuario con el comentario indicado por su id
        void eliminarLinkComentario(int idComentario);
        
        //destructor
        ~Producto();
};

#include "Comentario.h"
#include "Vendedor.h"

#endif
