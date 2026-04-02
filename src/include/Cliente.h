#ifndef CLIENTE
#define CLIENTE

#include <iostream>
#include "map"
#include "set"

#include "../datatypes/DTDireccion.h"
#include "../datatypes/Date.h"
#include "../datatypes/DTUsuario.h"
#include "IObserver.h"
#include "Notificacion.h"
#include "Usuario.h"
#include "Promocion.h"
#include "Compra.h"

using namespace std;

class Compra;

class Cliente : public Usuario, public IObserver {
    protected:
        DTDireccion direccion;
        string ciudadResidencia;
        set<Notificacion*> notificaciones;
        set<Compra* > compras;
        
    public:
        Cliente(DTUsuario usuario, DTDireccion direccion, string ciudadResidencia);
        
        // Getters & Setters
        virtual void setDireccion(DTDireccion direccion);
        virtual DTDireccion getDireccion();
        virtual void setCiudadResidencia(string ciudadResidencia);
        virtual string getCiudadResidencia();
        
        set<Notificacion*>& getNotificaciones();
        void eliminarNotificaciones();
        
        void notificar(Promocion* promocion)override;

        const set<Compra*>& getCompras();
        void asociarCompra(Compra* compra);

        virtual ~Cliente();
};

#endif