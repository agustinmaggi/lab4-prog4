#ifndef COMPRA_CONTROLLER_H
#define COMPRA_CONTROLLER_H

#include <string>
#include <set>
#include <map>
#include <ctime>
#include <tuple>
#include "../datatypes/Date.h"
#include "../datatypes/Date.h"
#include "../datatypes/DTProducto.h"
#include "../include/Compra.h"
#include "ProductoController.h"
#include "UsuarioController.h"
#include "../interfaces/ICompraController.h"

using namespace std;

class CompraController : public ICompraController {
    private:
        static CompraController* instancia;  
        Compra* compraActual = nullptr;
        set<Compra*> compras; // Almacena todas las compras
        Cliente* clienteActual; // Cliente actual seleccionado
    
        CompraController();
    public:

        // Getter
        static CompraController* getInstance(); 

        // Métodos de negocio
        void seleccionarCliente(string nickname) override;
        void iniciarCompra();
        void agregarProducto(int codigo, int cant) override;
        set<Promocion*> getPromosAplicables( Compra* compra) override;
        void aplicarDescuento() override;
        Compra* getCompraActual() override;
        void registrarCompra() override;
        void cancelarCompra() override;
        void setEnviadoProd( Producto* producto, bool enviado) override;

        set<Compra*> getCompras() override;
        set<Compra*> getComprasProd(Producto* prod) override;

        virtual ~CompraController();
};

#endif
