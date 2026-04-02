#include "DTUsuario.h"

DTUsuario::DTUsuario(string nickname, Date fechaNacimiento, string contrasena){
    this->nickname = nickname;
    this->fechaNacimiento = fechaNacimiento;
    this->contrasena = contrasena;
}

// Getters & Setters
string DTUsuario::getNickname() {
    return this->nickname;
}

string DTUsuario::getContrasena() {
    return this->contrasena;
}

Date DTUsuario::getFechaNacimiento() {
    return this->fechaNacimiento;
}
