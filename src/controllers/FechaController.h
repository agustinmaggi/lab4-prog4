#ifndef FECHACONTROLLER
#define FECHACONTROLLER

#include "../datatypes/Date.h"
#include "../interfaces/IFechaController.h"

class FechaController : public IFechaController {
    private:
        static FechaController* instancia;
        Date fechaActual;
    public:
        static FechaController* getInstance();

        Date getFechaActual() override;
        void setFechaActual(Date fecha) override;
        int compararFechas(Date primero, Date segundo) override;

        virtual ~FechaController();
};

#endif