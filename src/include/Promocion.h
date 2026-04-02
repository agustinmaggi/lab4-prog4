#ifndef PROMOCION
#define PROMOCION

#include <iostream>
#include <set>
#include <map>
#include <string>

#include "../datatypes/Date.h" 

using namespace std;

class Producto;
class Vendedor;

class Promocion {
    private:
        string nombre;
        int descuento;
        Date fechaVencimiento;
        string descripcion;
        Vendedor* vendedor;
        map<int, pair<int, Producto*>> productos; // < codigo, <cantMinima, Producto> >
    public:
        //constructor
        Promocion(string nombre, int descuento, Date fechaVencimiento, string descripcion);
        
        //getters
        string getNombre();
        int getDescuento();
        Date getFechaVencimiento();
        string getDescripcion();
        int getCantMinima(Producto* prod);
        set<Producto*> getProductosPromocion();

        //setters
        void setNombre(string nombre);
        void setDescuento(int descuento);
        void setFechaVencimiento(Date fechaVencimiento);
        void setDescripcion(string descripcion);
        
        //otras funciones
        string getNicknameVendedor();
        void setVendedor(Vendedor* vendedor);
        void agregarProducto(Producto* producto, int cantMinima);
        bool perteneceProducto (Producto* producto);
        string toString();
        
        //destructor
        virtual ~Promocion();

};

#include "Vendedor.h"
#include "Producto.h"

#endif
