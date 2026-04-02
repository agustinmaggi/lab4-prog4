#ifndef NOTIFICACION
#define NOTIFICACION

#include <iostream>
#include <set>
#include "Promocion.h"
#include "Producto.h"

using namespace std;

class Notificacion {
    private: 
        Promocion* promocion;
    public: 
        //constructor
        
        Notificacion(Promocion* promo);
        //getters
        string getNicknameVendedor();
        string getNombrePromo();
        set<Producto*> getProductos();
        
        //impresora
        string toString();
        
        //destroyer
        ~Notificacion();
};

#endif