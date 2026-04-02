#ifndef IFECHACONTROLLER
#define IFECHACONTROLLER

#include "../datatypes/Date.h"

class IFechaController {
    public:
        static IFechaController* getInstance();
        
        virtual Date getFechaActual() = 0;
        virtual void setFechaActual(Date fecha) = 0;
        virtual int compararFechas(Date primero, Date segundo) = 0;

        virtual ~IFechaController(){}
};

#endif
