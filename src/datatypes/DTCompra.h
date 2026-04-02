#ifndef DTCOMPRA
#define DTCOMPRA

#include <iostream>
#include <set>
#include "./Date.h"
#include "./DTProducto.h"

class DTCompra{
    private:
        std::string cliente;
        Date fechaCompra;
        std::set<DTProducto> productos;
    public:
        //constructor
        DTCompra(std::string cliente, Date fechaCompra, std::set<DTProducto> productos);
        
        //getters
        std::string getCliente();
        Date getFechaCompra();
        std::set<DTProducto> getProductos();
};

#endif
