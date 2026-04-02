#ifndef IOBSERVER
#define IOBSERVER

#include <set>

class Promocion;

class IObserver{
    public:
        virtual ~IObserver() = default;
        virtual void notificar(Promocion* promocion) = 0;
};

#include "Promocion.h"

#endif