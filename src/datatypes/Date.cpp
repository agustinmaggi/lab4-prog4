#include "Date.h"

Date::Date(int dia, int mes, int anio) {
    this->dia = dia;
    this->mes = mes;
    this->anio = anio;
}

int Date::getDia(){
    return dia;
}

int Date::getMes(){
    return mes;
}

int Date::getAnio(){
    return anio;
}

std::string Date::toString(){
    return std::to_string(this->dia) + "/" + std::to_string(this->mes) + "/" + std::to_string(this->anio);
}

// true si la fecha es mas antigua f
bool Date::operator<(Date&f){
    bool res = false;
    if (this->anio < f.anio){
        res = true;
    } else if (this->anio == f.anio && this->mes < f.mes){
        res = true;
    } else if (this->anio == f.anio && this->mes == f.mes && this->dia <= f.dia){
        res = true;
    }
    return res;          
}
