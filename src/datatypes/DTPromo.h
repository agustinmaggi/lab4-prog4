#ifndef DTPROMOCION
#define DTPROMOCION

#include <iostream>
#include <set>
#include "../datatypes/Date.h"
#include "../include/Producto.h"

class DTPromocion {
    private:
        std::string nombre;
        Date fechaVencimiento;
        std::string descripcion;
    public:
        //constructor
        DTPromocion(std::string nombre, Date fechaVencimiento, std::string descripcion);
        
        //getters
        std::string getNombre();
        Date getFechaVencimiento();
        std::string getDescripcion();
};

#endif