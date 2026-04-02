#ifndef CATEGORIA_H
#define CATEGORIA_H

#include <string>


enum class Categoria {
    Ropa,
    Electrodomesticos,
    Otros
};

inline std::string categoriaToString(Categoria categoria) {
    switch (categoria) {
        case Categoria::Ropa: return "Ropa";
        case Categoria::Electrodomesticos: return "Electrodomésticos";
        case Categoria::Otros: return "Otros";
        default: return "Desconocido";
    }
}


#endif 
