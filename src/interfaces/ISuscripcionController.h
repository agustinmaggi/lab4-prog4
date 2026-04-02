#ifndef ISUSCRIPCIONCONTROLLER
#define ISUSCRIPCIONCONTROLLER

#include <iostream>
#include <set>
#include "../include/Notificacion.h"
#include "../include/Cliente.h"

class ISuscripcionController {
    public:
        static ISuscripcionController* getInstance();
        
        virtual set<string> getNoSuscriptos(Cliente* c) = 0;
        virtual set<string> listarVendedoresSuscrito(Cliente* c) = 0;
        virtual set<Notificacion*> listarNotificaciones(Cliente* c) = 0;
        virtual void agregarSuscripciones(set<string>& vendedores, Cliente* c) = 0;
        virtual void eliminarSuscripciones(set<string>& vendedores, Cliente* c) = 0;
        virtual void eliminarNotificaciones(Cliente* &c) = 0;

        virtual ~ISuscripcionController(){}
};

#endif