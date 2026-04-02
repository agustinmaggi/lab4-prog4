#ifndef FABRICA
#define FABRICA

#include "../interfaces/IUsuarioController.h"
#include "../interfaces/IProductoController.h"
#include "../interfaces/ICompraController.h"
#include "../interfaces/ISuscripcionController.h"
#include "../interfaces/IFechaController.h"

class Fabrica {
    private:
        static Fabrica* instancia;
        Fabrica();
    public:
        static Fabrica* getInstance();

        IUsuarioController* getIUsuarioController();
        IProductoController* getIProductoController();
        ICompraController* getICompraController();
        ISuscripcionController* getISuscripcionController();
        IFechaController* getIFechaController();
        ~Fabrica();
}; 

#endif
