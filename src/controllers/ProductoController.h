#ifndef PRODUCTOCONTROLLER
#define PRODUCTOCONTROLLER


#include <iostream>
#include "../interfaces/IProductoController.h"
#include "UsuarioController.h"
#include "FechaController.h"
#include <set>
#include "../datatypes/DTProducto.h"
#include "../datatypes/DTPromo.h"
#include "../include/Vendedor.h"
#include "../include/Producto.h"
#include "../include/Promocion.h"

using namespace std;

class ProductoController : public IProductoController {
    private:
        static ProductoController* instancia;
        ProductoController();
        set<Producto*> productos;
        set<Promocion*> promociones;
        Producto* prod;  // Variable para almacenar la instancia de Producto seleccionada
        Promocion* promo; //idem com promocion
        Vendedor* vendedorSeleccionado;

    public:
        static ProductoController* getInstance();

        void crearProducto(string nombre, int stock, float precio, string descripcion, Categoria categoria) override;
        void crearPromocion(string nombre, int descuento, Date fechaVencimiento, string descripcion) override;
        void seleccionarVendedorProducto(string nickVendedor) override; //selecciona y linkea al producto
        void seleccionarVendedorPromocion(string nickVendedor) override; //selecciona y linkea a la promocion
        void seleccionarProducto(int codProducto) override;
        void agregarProducto(int cantMinima) override;
        void altaPromocion() override;
        set<DTProducto> listarDatosProductos() override;
        const set<Producto*>& listarProductos() override;
        Producto* getProducto(int codigo) override; 
        Promocion* getPromocion(string nombre) override;
        set<Promocion*> listarPromocionesVigentes() override;

        virtual ~ProductoController();
};

#endif