#ifndef DATE_H
#define DATE_H

#include <string>

class Date {
private:
    int dia;
    int mes;
    int anio;

public:
    // Creator
    Date(int dia = 0, int mes = 0, int anio = 0); 
    
    // Getters
    int getDia();
    int getMes();
    int getAnio();
    
    // Operators
    std::string toString();
    bool operator<(Date &f);
    
};

#endif