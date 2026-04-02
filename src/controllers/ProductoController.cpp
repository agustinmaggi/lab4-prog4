#include "./ProductoController.h"

ProductoController* ProductoController::instancia = nullptr;

ProductoController::ProductoController(){}

ProductoController* ProductoController::getInstance(){
    if(instancia == nullptr) {
        instancia = new ProductoController();
    }
    return instancia;
}

void ProductoController::crearProducto(string nombre, int stock, float precio, string descripcion, Categoria categoria){
    int codigo = 1; //inicializado en 1 el codigo
    if(!this->productos.empty()){ //si el set no es vacio
        Producto* lastprod = *(this->productos).rbegin(); //te da el ultimo elemento
        codigo = lastprod->getCodigo() + 1; 
    }
    Producto* prod = new Producto(codigo, nombre, stock, precio, descripcion, categoria);
    this->vendedorSeleccionado->asociarProducto(prod);
    prod->asociarVendedor(this->vendedorSeleccionado);
    this->productos.insert(prod);
}

void ProductoController::crearPromocion(string nombre, int descuento, Date fechaVencimiento, string descripcion){
    Promocion * p = new Promocion(nombre, descuento, fechaVencimiento, descripcion); //arreglar en promo
    this->promociones.insert(p);
    this->promo = p; //el controlador del producto recuerda la promocion
}

void ProductoController::seleccionarVendedorProducto(string nickVendedor) {
    // Obtener la instancia de UsuarioController (lo usa en el dc)
    UsuarioController* cUsuario = UsuarioController::getInstance();

    // Obtener el Vendedor a través del UsuarioController
    Vendedor* v = cUsuario->getVendedor(nickVendedor);

    this->vendedorSeleccionado = v;
}

void ProductoController::seleccionarVendedorPromocion(string nickVendedor) {
    // Obtener la instancia de UsuarioController (lo usa en el dc)
    UsuarioController* cUsuario = UsuarioController::getInstance();

    // Obtener el Vendedor a través del UsuarioController
    Vendedor* v = cUsuario->getVendedor(nickVendedor);

    this->vendedorSeleccionado = v;
    // Verificar si el vendedor fue encontrado
    if (v != nullptr) {
       v->asociarPromocion(this->promo);
    }
    //si el vendedor no se encuentra no hace nada
}

void ProductoController::seleccionarProducto(int codProducto) {
    // Buscar el producto por su código
    for (Producto* producto : productos) { //lo busco en mi set
        if (producto->getCodigo() == codProducto) { //si es el mismo codigo lo agarro y lo seteo como mi producto
            prod = producto;
            break;
        }
    }
}

void ProductoController::agregarProducto(int cantMinima) {
    if (prod && promo) {
        promo->agregarProducto(prod, cantMinima);
    }
}

void ProductoController::altaPromocion() {
    if (promo) {
        // 1. Añadir la promoción al conjunto de promociones
        promociones.insert(promo);
        this->promo->setVendedor(vendedorSeleccionado);
        // 2. Notificar a los suscriptores
        if (vendedorSeleccionado) {
            vendedorSeleccionado->notificarSuscriptores(promo);
        }

        // Reiniciar la promoción para la próxima
        promo = nullptr;
    }
}

const set<Producto*>& ProductoController::listarProductos() {
    return this->productos;
}

// Método para listar datos de productos en modo datatype
set<DTProducto> ProductoController::listarDatosProductos() {
    set<DTProducto> datosProductos; //creo el set

    // Iterar sobre el set de productos, revisar si es la manera adecuada
    for ( std::set<Producto *>::iterator it = productos.begin(); it != productos.end(); ++it) {
        Producto* producto = *it;
        // Crear un DTProducto a partir del producto actual en el que estoy
        DTProducto dtProducto(
            producto->getCodigo(),
            producto->getNombre(),
            producto->getStock(),
            producto->getPrecio(),
            producto->getDescripcion(),
            producto->getCategoria()
        );
        // Agregar el DTProducto al set de datosProductos
        datosProductos.insert(dtProducto);
    }
    return datosProductos; //retorno el set
}

Producto* ProductoController::getProducto(int codigo){
    for(Producto* producto : this->productos){
        if (producto->getCodigo() == codigo) 
            return producto;
    }
    return nullptr;
}

Promocion* ProductoController::getPromocion(string nombre){
    for(Promocion* promocion : this->promociones){
        if (promocion->getNombre() == nombre) 
            return promocion;
    }
    return nullptr;
}

set<Promocion*> ProductoController::listarPromocionesVigentes(){
    set<Promocion*> promoVigentes;
    FechaController* cFecha = FechaController::getInstance();

    for(Promocion* promo: this->promociones){
        if(cFecha->compararFechas(promo->getFechaVencimiento(),cFecha->getFechaActual()) != 1){
            promoVigentes.insert(promo);
        }
    }
    return promoVigentes;

}

//voy a iterar en los sets e ir eliminando, luego se destruyen
ProductoController::~ProductoController() {
    for (set<Producto*>::iterator it = productos.begin(); it != productos.end(); ++it) {
        delete *it; //eliminar el objeto Producto apuntado por el iterador
    }
    productos.clear(); //limpiar el set después de eliminar los elementos

    //liberar memoria de promociones
    for (set<Promocion*>::iterator it = promociones.begin(); it != promociones.end(); ++it) {
        delete *it; //eliminar el objeto Promocion apuntado por el iterador
    }
    promociones.clear(); //limpiar el set después de eliminar los elementos
    
}
