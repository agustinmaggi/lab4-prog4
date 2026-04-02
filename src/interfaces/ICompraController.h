#ifndef ICOMPRACONTROLLER
#define ICOMPRACONTROLLER

// #include "../controllers/CompraController.h"
#include "../include/Compra.h"
#include "../datatypes/DTCompra.h"
#include <set>

using namespace std;

class ICompraController {
    public:
        static ICompraController* getInstance();

        virtual void seleccionarCliente(string nickname) = 0;
        virtual void iniciarCompra() = 0;
        virtual void agregarProducto(int codigo, int cant) = 0;
        virtual set<Promocion*> getPromosAplicables( Compra* compra) = 0;
        virtual void aplicarDescuento() = 0;
        virtual Compra* getCompraActual() = 0;
        virtual void registrarCompra() = 0;
        virtual void cancelarCompra() = 0;
        virtual void setEnviadoProd( Producto* producto, bool enviado) = 0;

        //otras funciones
        virtual set<Compra*> getCompras() = 0;
        virtual set<Compra*> getComprasProd(Producto* prod) = 0;

        virtual ~ICompraController(){};
};


#endif
