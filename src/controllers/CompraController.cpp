#include "CompraController.h"

CompraController* CompraController::instancia = nullptr;

CompraController::CompraController(){}

// Implementación de getInstancia para seguir el patrón Singleton
CompraController* CompraController::getInstance() {
    if (instancia == nullptr) {
        instancia = new CompraController();
    }
    return instancia;
}

// Métodos para manipular compras
void CompraController::seleccionarCliente(string nickname) {
    UsuarioController* usuarioCtrl = UsuarioController::getInstance();
    Cliente* cliente = usuarioCtrl->getCliente(nickname);
    this->clienteActual = cliente;
}

void CompraController::iniciarCompra() {
    FechaController* fc = FechaController::getInstance();
    Date fechaActual = fc->getFechaActual();

    if (clienteActual != nullptr) {
        // Crear una nueva compra
        Compra* nuevaCompra = new Compra(fechaActual);
        compraActual = nuevaCompra;
        nuevaCompra->asociarComprador(clienteActual); // Asociar cliente actual
    }
    // // Opcional
    // else {
    //     std::cerr << "Error: No hay un cliente seleccionado para iniciar la compra." << std::endl;
    // }
}

void CompraController::agregarProducto(int codigo, int cantidad) {
    // Obtenemos la instancia del ProductoController
    ProductoController* prodCtrl = ProductoController::getInstance();

    // Buscamos el producto por su código
    Producto* producto = prodCtrl->getProducto(codigo); // Esperar a ver si se implementa con Producto* o con DTProducto
    if (producto == nullptr) {
        // std::cout << "Producto no encontrado con el código: " << codigo << std::endl;
        return;
    }
    if (producto->getStock() < cantidad) {
        // cout << "No hay stock suficiente" << endl;
        return;
    }else if (this->compraActual != nullptr && !compraActual->productoPertenece( producto)) {
        // Creamos un nuevo envío con la cantidad especificada
        Envio* envio = new Envio(false, cantidad);
        envio->setProducto(producto);
        // Agreagamos el envio a la compra actual
        compraActual->agregarEnvio(envio);
        // Le agregamos el envio al vendedor
        producto->getVendedor()->agregarEnvio(envio);
        // Restamos al stock
        producto->setStock(producto->getStock() - cantidad);
    } else {
        // std::cout << "No hay una compra activa para agregar el producto." << std::endl;
        return;
    }
}

Compra* CompraController::getCompraActual(){
   return this->compraActual;
}


void CompraController::registrarCompra() {
    FechaController* fc = FechaController::getInstance();
    this->compraActual->setFechaActual(fc->getFechaActual());
    this->clienteActual->asociarCompra(this->compraActual);
    compras.insert(compraActual);
}

void CompraController::cancelarCompra() {
    if (compraActual == nullptr) {
        std::cout << "Error: No hay una compra activa para cancelar." << std::endl;
        return;
    }
    compras.erase(compraActual);
    delete compraActual;
    compraActual = nullptr;
}

set<Compra*> CompraController::getCompras() {
    return this->compras;
}

set<Compra*> CompraController::getComprasProd(Producto* prod) {
    set<Compra*> comprasProd;

    for (Compra* compra : this->compras){
        std::set<Envio*> envios = compra->getEnvios();
        for (Envio * envio : envios) {
            if (compra->productoPertenece(prod) && ((envio->getProducto() == prod) && !envio->getEnviado())) {
                comprasProd.insert(compra);
            }
        }
    }

    return comprasProd;
}

void CompraController::setEnviadoProd( Producto* producto, bool enviado) {
    std::set<Envio*> envios = this->compraActual->getEnvios();
    for ( Envio * envio : envios) {
        if ( producto == envio->getProducto() ) {
            envio->setEnviado(enviado);
            return;
        }

    }
}

set<Promocion*> CompraController::getPromosAplicables( Compra* compra) {
    set<Promocion*> promocionesAplicables;
    for ( Promocion* promo : ProductoController::getInstance()->listarPromocionesVigentes()) {
        set<Producto*> productos = promo->getProductosPromocion();
        bool esAplicable = true;
        for ( Producto* prod : productos) {
            if( compra->getCantidadProd(prod) < promo->getCantMinima(prod)) {
                esAplicable = false;
                break;
            }
        }
        if (esAplicable)
            promocionesAplicables.insert(promo); 
    }
    return promocionesAplicables;
}

void CompraController::aplicarDescuento() {
    Compra* compra = this->compraActual;
    float nuevoMontoFinal = 0;
    // Obtiene las promociones aplicables a la compra
    std::set<Promocion*> promocionesAplicables = getPromosAplicables(compra);
    std::map<Producto*, float> descuentos;

    for (Promocion* promo : promocionesAplicables) {
        float descuento = promo->getDescuento();
        float factorDescuento = (100.0f - descuento) / 100.0f;

        std::set<Producto*> productosPromo = promo->getProductosPromocion();

        // Asigna el descuento a cada producto de la promoción
        for (Producto* producto : productosPromo) {
            descuentos[producto] = factorDescuento;
        }
    }

    // Obtener todos los productos en la compra
    std::set<Producto*> productosCompra = compra->getProductosCompra();

    for (Producto* producto : productosCompra) {
        int cantidad = compra->getCantidadProd(producto);
        float precio = producto->getPrecio();

        // Aplicar el descuento si el producto tiene uno asignado
        if (descuentos.find(producto) != descuentos.end()) {
            precio *= descuentos[producto];
        }

        // Sumar al monto final
        nuevoMontoFinal += precio * cantidad;
    }

    // Actualizar el monto final en la compra
    compra->setMontoFinal(nuevoMontoFinal);

}

CompraController::~CompraController() {
    // Eliminar todas las compras gestionadas por este controlador
    for (Compra* compra : compras) {
        delete compra;
    }
}
