#include "../include/Notificacion.h"
#include <sstream>

Notificacion::Notificacion(Promocion* promo){
    this->promocion = promo;
}
string Notificacion::getNicknameVendedor(){
    return this->promocion->getNicknameVendedor();
}

string Notificacion::getNombrePromo(){
    return this->promocion->getNombre();
}

set<Producto*> Notificacion::getProductos(){
    return this->promocion->getProductosPromocion();
}

string Notificacion::toString(){
    stringstream notifString;
    notifString << "Vendedor: " << this->getNicknameVendedor() << endl;
    notifString <<  "Nombre Promocion: " << this->getNombrePromo() << endl;
    notifString <<  "Productos: "<<endl;
    for (Producto* producto : this->getProductos())
        notifString <<"   "<<producto->toString() <<endl;

    notifString <<  endl;

    return notifString.str();
}

Notificacion::~Notificacion(){

}
