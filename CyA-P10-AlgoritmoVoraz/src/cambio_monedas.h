// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica: Algoritmos Voraces - Problema del Cambio de Monedas
// Autor: Giuseppe Fuentes Moreno
// Correo: alu0101644080@ull.edu.es
// Fecha: 14/12/2026
// Archivo: cambio_monedas.h
// Descripción: Contiene la definición de la clase CambioMonedas, la estructura
//              auxiliar Denominacion y las declaraciones de las funciones de
//              ayuda al usuario.

#ifndef CAMBIO_MONEDAS_H
#define CAMBIO_MONEDAS_H

#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <cmath>
#include <iomanip>

void MostrarUso();
void MostrarAyuda();

struct Denominacion {
  int valor_centimos;
  std::string etiqueta;
};

struct ItemSolucion {
  Denominacion moneda;
  int cantidad;
};

class CambioMonedas {
 public:
  CambioMonedas(bool incluir_billetes = false, bool formato_agrupado = false, bool modo_optimo = false);
  ~CambioMonedas() {};

  void CalcularCambio(double cantidad_euros);
  friend std::ostream& operator<<(std::ostream& out, const CambioMonedas& cambio);

 private:
  void InicializarCandidatos();
  void AlgoritmoVorazClasico(int objetivo_centimos);
  void AlgoritmoVorazOptimo(int objetivo_centimos);
  void RegistrarMoneda(const Denominacion& candidata, int cantidad = 1);

  bool incluir_billetes_;
  bool formato_agrupado_;
  bool modo_optimo_;

  std::vector<Denominacion> candidatos_;
  std::list<ItemSolucion> solucion_;
  int total_monedas_{0};
};

#endif