#ifndef ENVIO
#define ENVIO

#include "Producto.h"

class Envio {
    private:
        bool enviado;
        int cantProd;
        Producto* prod;
    public:
        //constructor
        Envio(bool enviado, int cantProd);
        
        //getters
        Producto* getProducto();
        int getCantProd();
        bool getEnviado();
       
        //setters
        void setProducto(Producto* p);
        void setCantProd(int cant);
        void setEnviado(bool state);
        
        //destructor
        ~Envio();
};

#endif
