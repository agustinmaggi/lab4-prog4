#include "./Fabrica.h"

#include "../controllers/UsuarioController.h"
#include "../controllers/ProductoController.h"
#include "../controllers/CompraController.h"
#include "../controllers/SuscripcionController.h"

Fabrica* Fabrica::instancia = nullptr;

Fabrica::Fabrica(){}


Fabrica* Fabrica::getInstance(){
	if (instancia == nullptr)
		instancia = new Fabrica();
	return instancia;
}


IUsuarioController* Fabrica::getIUsuarioController() {
    return UsuarioController::getInstance();
}

IProductoController* Fabrica::getIProductoController() {
    return ProductoController::getInstance();
}

ICompraController* Fabrica::getICompraController() {
    return CompraController::getInstance();
}

ISuscripcionController* Fabrica::getISuscripcionController() {
    return SuscripcionController::getInstance();
}

IFechaController* Fabrica::getIFechaController() {
    return FechaController::getInstance();
}

Fabrica::~Fabrica(){

}
