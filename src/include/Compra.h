#ifndef COMPRA
#define COMPRA

#include <iostream>
#include <set>

#include "../datatypes/Date.h"
#include "../include/Envio.h"
#include "../include/Producto.h"
#include "Cliente.h"

class Cliente;
class Compra {
    private:
        Date fechaCompra;
        Cliente* comprador;
        std::set<Envio*> envios; 
        std::map<Producto*, int> productos;
        float montoFinal;
    public:
        //constructor
        Compra(Date fechaCompra);
        
        //getters
        Date getFechaCompra();
        std::set<Envio*> getEnvios();
        std::set<Producto*> getProductosCompra();
        Cliente* getComprador();
        int getCantidadProd(Producto* producto);
        
        //setters
        void asociarComprador(Cliente* c);
        void setMontoFinal(float monto);
        
        //operaciones
        float getMontoFinal();
        void agregarEnvio(Envio* env);
        void setFechaActual(Date fecha);
        bool productoPertenece(Producto* producto); // decuelve si el producto pertenece a la compra
        
        //destructor
        ~Compra();
};

#endif
