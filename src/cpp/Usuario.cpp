#include "../include/Usuario.h"

Usuario::Usuario(DTUsuario usuario)
    : nickname(usuario.getNickname()), fechaNacimiento(usuario.getFechaNacimiento()), contrasena(usuario.getContrasena()){}

void Usuario::setNickname(string nickname){
    this->nickname = nickname;
}

string Usuario::getNickname(){
    return this->nickname;
}

void Usuario::setFechaNacimiento(Date fechaNacimiento){
    this->fechaNacimiento = fechaNacimiento;
}

Date Usuario::getFechaNacimiento(){
    return this->fechaNacimiento;
}

void Usuario::setContrasena(string contrasena){
    this->contrasena = contrasena;
}

const map<int, Comentario*>& Usuario::getComentarios(){
    return this->comentarios;
}

Comentario* Usuario::getComentario(int id){
    return this->comentarios[ id ];
}

void Usuario::crearLinkComentario(Comentario* comentario){
    this->comentarios[ comentario->getId() ] = comentario;
}

void Usuario::eliminarLinkComentario(int idComentario){
    this->comentarios.erase(idComentario);
}

Usuario::~Usuario(){
    comentarios.clear();
}