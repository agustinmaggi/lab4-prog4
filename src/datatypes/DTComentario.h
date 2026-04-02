#ifndef DTCOMENTARIO_H
#define DTCOMENTARIO_H

#include <string>
#include "Date.h"

class DTComentario {
private:
    int id;
    std::string usuario_nickname;
    std::string texto;
    Date fecha; 

public:
    // Constructor
    DTComentario(int id, const std::string& usuario_nickname, const std::string& texto, Date& fecha);

    // Getters
    int getId() const;
    std::string getUsuarioNickname() const;
    std::string getTexto() const;
    std::string getFecha();
};

#endif
