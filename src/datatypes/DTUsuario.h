#ifndef DTUSUARIO
#define DTUSUARIO

#include <iostream>
#include "Date.h"

using namespace std;

class DTUsuario {
    private:
        string nickname;
        Date fechaNacimiento;
        string contrasena;
    public:
        DTUsuario(string nickname = "", Date fechaNacimiento = 0, string contrasena = "");
        
        // Getters & Setters
        string getNickname();
        string getContrasena();
        Date getFechaNacimiento();
};

#endif