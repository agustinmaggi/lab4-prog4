#include "DTComentario.h"
#include <sstream>

// Constructor
DTComentario::DTComentario(int id, const std::string& usuario_nickname, const std::string& texto, Date& fecha)
    : id(id), usuario_nickname(usuario_nickname), texto(texto), fecha(fecha) {}

// Getters
int DTComentario::getId() const {
    return id;
}

std::string DTComentario::getUsuarioNickname() const {
    return usuario_nickname;
}

std::string DTComentario::getTexto() const {
    return texto;
}

std::string DTComentario::getFecha() {
    std::stringstream ss;
    ss << fecha.getDia() << "/" << fecha.getMes() << "/" << fecha.getAnio();
    return ss.str();
}
