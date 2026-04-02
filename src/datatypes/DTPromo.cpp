#include "../datatypes/DTPromo.h"

DTPromocion::DTPromocion(std::string nombre, Date fechaVencimiento, std::string descripcion){
    this->nombre = nombre;
    this->fechaVencimiento = fechaVencimiento;
    this->descripcion = descripcion;
}

std::string DTPromocion::getNombre(){
    return this->nombre;
}

Date DTPromocion::getFechaVencimiento(){
    return this->fechaVencimiento;
}

std::string DTPromocion::getDescripcion(){
    return this->descripcion;
}