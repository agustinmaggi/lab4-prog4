#include "../include/Comentario.h"

Comentario::Comentario(int id, std::string texto, Date fecha, Producto* prod, Comentario* origen, std::string nickname)
    : id(id), texto(texto), fechaPublicado(fecha), producto(prod), origen(origen), nickname(nickname) {

    }

string Comentario::getNickname(){
    return this->nickname;
}

Comentario* Comentario::getOrigen(){
    return this->origen;
}

map<int, Comentario*> Comentario::getRespuestas(){
    return this->respuestas;
}

std::tuple<int, std::string, Date, Producto*, std::string> Comentario::getInfoComentario() const{
    int id = this->id;
    std::string texto = this->texto;
    Date fecha = this->fechaPublicado; 
    Producto* prod = this->producto;
    std::string nickname = this->nickname;
    return std::make_tuple(id, texto, fecha, prod, nickname);
}

void Comentario::eliminarRespuestas() {
    for(const pair<int, Comentario*> respuesta : this->respuestas){
        eliminarLinkRespuesta(respuesta.first);
        respuesta.second->eliminarRespuestas();
        delete respuesta.second;
    }
    respuestas.clear();
}

Producto* Comentario::getProducto() {
    if(this->origen != nullptr) 
        return this->origen->getProducto();
    return this->producto;
}


int Comentario::getId(){
    return this->id;
}

std::string Comentario::getTexto(){
    return this->texto;
}


void Comentario::asociarRespuesta(Comentario* comentario){
    this->respuestas[ comentario->getId() ] = comentario;
}

void Comentario::eliminarLinkRespuesta(int id){
    this->respuestas.erase(id);
}

Comentario::~Comentario(){
    
}