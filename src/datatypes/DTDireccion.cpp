#include "./DTDireccion.h"

DTDireccion::DTDireccion(std::string c, int n){
    this->calle = c;
    this->numPuerta = n;
}

std::string DTDireccion::getCalle(){
    return this->calle;
}

int DTDireccion::getNumPuerta(){
    return this->numPuerta;
}

std::ostream& operator<<(std::ostream& os, DTDireccion direccion){
    os << direccion.getCalle() << " " << direccion.getNumPuerta();
    return os;
}