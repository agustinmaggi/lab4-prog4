#ifndef VENDEDOR
#define VENDEDOR

#include <iostream>
#include <map>

#include "Usuario.h"
#include "IObserver.h"
#include "../datatypes/DTUsuario.h"

using namespace std;

class Envio;
class Promocion;
class Producto;

class Vendedor : public Usuario {
    protected:
        string RUT;
        // codigoProducto : int, Producto : *Producto
        map<int, Producto*> productos;
        // nombrePromo : string, Producto : *Producto
        map<string, Promocion*> promociones;
        // nickname : string, Observers(Clientes) : *IObserver
        map<string, IObserver*> suscriptores;

        set<Envio*> envios;
    public:

        Vendedor(DTUsuario usuario, string RUT);
        
        // Getters & Setters
        void setRUT(string RUT);
        string getRUT();
        set<Envio*> getEnvios();

        //Productos
        const map<int, Producto*>& getProductos();
        void asociarProducto(Producto* producto);

        //preciso una funcion que me de un set de productos que tienen por lo menos un envio pendiente
        set<Producto*> getNoEnviados();

        //Promociones
        const map<string, Promocion*>& getPromociones();
        void asociarPromocion(Promocion* promocion);

        //Envios
        void agregarEnvio(Envio* envio);

        //Suscriptores
        bool esSuscriptor(string nickname);
        const map<string, IObserver*>& getObservers();
        void agregarSuscriptor(string nickname, IObserver* suscriptor);
        void eliminarSuscriptor(string nickname);
        void notificarSuscriptores(Promocion* promocion);

        //Destructor
        virtual ~Vendedor();
};

#include "Producto.h" 
#include "Promocion.h" 
#include "Envio.h"

#endif