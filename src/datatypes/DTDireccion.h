#ifndef DTDIRECCION
#define DTDIRECCION

#include <iostream>

class DTDireccion {
    private:
        std::string calle;
        int numPuerta;
    public:
        //creator
        DTDireccion(std::string calle = "", int numPuerta = 0);
        
        //getters
        std::string getCalle();
        int getNumPuerta();

        friend std::ostream& operator<<(std::ostream& os, DTDireccion direccion);
};

#endif