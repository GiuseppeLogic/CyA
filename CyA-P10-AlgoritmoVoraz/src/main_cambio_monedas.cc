// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica: Algoritmos Voraces - Problema del Cambio de Monedas
// Autor: Giuseppe Fuentes Moreno
// Correo: alu0101644080@ull.edu.es
// Fecha: 14/12/2026
// Archivo: main_cambio_monedas.cc
// Descripción: Contiene la función principal (main) del programa, encargada de
//              procesar los argumentos y opciones (-e, -b, -o) de la línea de
//              comandos e instanciar la clase CambioMonedas.

#include "cambio_monedas.h"
#include <algorithm>

int main(int argc, char* argv[]) {
  if (argc == 2 && std::string{argv[1]} == "--help") {
    MostrarAyuda();
    return 0;
  }

  if (argc < 2) {
    MostrarUso();
    return 1;
  }

  bool formato_agrupado{false};
  bool incluir_billetes{false};
  bool modo_optimo{false};
  bool cantidad_encontrada{false};
  double cantidad{0.0};

  for (int i{1}; i < argc; ++i) {
    std::string argumento{argv[i]};

    if (argumento == "-e") {
      formato_agrupado = true;
    } else if (argumento == "-b") {
      incluir_billetes = true;
    } else if (argumento == "-o") {
      modo_optimo = true;
    } else if (!cantidad_encontrada) {
      // Permitir tanto punto como coma decimal en la entrada
      std::replace(argumento.begin(), argumento.end(), ',', '.');
      try {
        size_t pos{0};
        cantidad = std::stod(argumento, &pos);
        if (pos != argumento.size() || cantidad < 0.0) {
          std::cout << "Error: La cantidad debe ser un numero real no negativo.\n";
          MostrarUso();
          return 1;
        }
        cantidad_encontrada = true;
      } catch (const std::exception&) {
        std::cout << "Error: Argumento no reconocido '" << argv[i] << "'.\n";
        MostrarUso();
        return 1;
      }
    } else {
      std::cout << "Error: Demasiados argumentos.\n";
      MostrarUso();
      return 1;
    }
  }

  if (!cantidad_encontrada) {
    std::cout << "Error: Falta indicar la cantidad n.\n";
    MostrarUso();
    return 1;
  }

  CambioMonedas cambio{incluir_billetes, formato_agrupado, modo_optimo};
  cambio.CalcularCambio(cantidad);
  std::cout << cambio;

  return 0;
}