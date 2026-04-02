#ifndef SUSCRIPCIONCONTROLLER
#define SUSCRIPCIONCONTROLLER

#include <iostream>
#include <set>
#include "../include/Notificacion.h"
#include "UsuarioController.h"
#include "../include/Cliente.h"
#include "../interfaces/ISuscripcionController.h"

using namespace std;

class SuscripcionController : public ISuscripcionController{
    private:
        static SuscripcionController* instancia;
        SuscripcionController();

    public:
        static SuscripcionController* getInstance();
        set<string> getNoSuscriptos(Cliente* c) override;
        set<string> listarVendedoresSuscrito(Cliente* c) override;
        set<Notificacion*> listarNotificaciones(Cliente* c) override;
        void agregarSuscripciones(set<string>& vendedores, Cliente* c) override;
        void eliminarSuscripciones(set<string>& vendedores, Cliente* c) override;
        void eliminarNotificaciones(Cliente* &c) override;

        virtual ~SuscripcionController();
};

#endif