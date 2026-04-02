#ifndef IPRODUCTOCONTROLLER
#define IPRODUCTOCONTROLLER

#include <iostream>
#include <set>

#include "../datatypes/DTProducto.h"
#include "../datatypes/DTPromo.h"

#include "../include/Vendedor.h"

using namespace std;

class IProductoController {
    public:
        static IProductoController* getInstance();

        virtual void crearProducto(string nombre, int stock, float precio, string descripcion, Categoria categoria) = 0; //agregada
        virtual void crearPromocion(string nombre, int descuento, Date fechaVencimiento, string descripcion) = 0;
        virtual void seleccionarVendedorProducto(string nickVendedor) = 0; 
        virtual void seleccionarVendedorPromocion(string nickVendedor) = 0;
        virtual void seleccionarProducto(int codProducto) = 0;
        virtual void agregarProducto(int cantMinima) = 0;
        virtual void altaPromocion() = 0;
        virtual set<DTProducto> listarDatosProductos() = 0;
        virtual const set<Producto*>& listarProductos() = 0;
        virtual Producto* getProducto(int codigo) = 0;
        virtual Promocion* getPromocion(string nombre) = 0;
        virtual set<Promocion*> listarPromocionesVigentes() = 0;
        
        virtual ~IProductoController(){}
};

#endif