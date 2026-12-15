// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica: Divide y Vencerás - Multiplicación de Enteros Grandes (Karatsuba)
// Autor: Giuseppe Fuentes Moreno
// Correo: alu0101644080@ull.edu.es
// Fecha: 15/12/2026
// Archivo: big_int.h
// Descripción: Definición de la clase BigInt adaptada al estilo Google C++ Style Guide.

// Guardas de inclusión: evitan que el compilador procese este archivo dos veces
// si se incluye desde distintos ficheros .cc (previene errores de redefinición).
#ifndef BIG_INT_H
#define BIG_INT_H

#include <iostream>   // Para flujos de entrada/salida (std::cin, std::cout, std::ostream, std::istream)
#include <string>     // Contenedor principal donde guardamos los dígitos como caracteres
#include <vector>     // Contenedor auxiliar usado en la multiplicación clásica O(n^2)
#include <algorithm>  // Para funciones como std::max y std::swap
#include <random>     // Para el generador moderno de números aleatorios (std::mt19937)
#include <stdexcept>  // Para lanzar excepciones estándar (std::invalid_argument, std::underflow_error)

// Declaraciones de funciones libres (no pertenecen a la clase BigInt) para ayuda en consola
void MostrarUso();
void MostrarAyuda();

class BigInt {
 public:
  // =========================================================================
  // CONSTRUCTORES Y DESTRUCTOR
  // =========================================================================
  
  // Constructor por defecto y desde entero sin signo.
  // Al tener "= 0", si escribes "BigInt x;" se inicializa automáticamente a 0.
  BigInt(unsigned long long numero = 0);

  // Constructor desde std::string.
  // "explicit" evita conversiones automáticas peligrosas (ej. pasar un string donde se espera un BigInt
  // sin querer), obligando a llamarlo de forma consciente: BigInt("123").
  explicit BigInt(const std::string& cadena);

  // Constructor desde cadena literal de C (ej. BigInt("99999")).
  BigInt(const char* cadena);

  // "= default" indica al compilador que genere la copia y destrucción estándar,
  // ya que std::string gestiona su propia memoria dinámica de forma segura.
  BigInt(const BigInt& otro) = default;
  ~BigInt() = default;

  // =========================================================================
  // MÉTODOS DE CONSULTA Y UTILIDAD
  // =========================================================================

  // Devuelve cuántos dígitos tiene el número (el tamaño de la cadena interna).
  // El "const" final garantiza que este método no modifica el objeto.
  size_t Longitud() const { return digitos_.size(); }

  // Comprueba si el número vale exactamente 0 (longitud 1 y carácter '0').
  bool EsCero() const { return digitos_.size() == 1 && digitos_[0] == '0'; }

  // Como digitos_[0] guarda las unidades (el dígito menos significativo), basta
  // mirar si esa última cifra es impar para saber si todo el número lo es.
  bool EsImpar() const { return ((digitos_[0] - '0') % 2) != 0; }

  // Método "static": se puede llamar sin tener un objeto previo (BigInt::GenerarAleatorio(100)).
  static BigInt GenerarAleatorio(size_t num_digitos);

  // =========================================================================
  // OPERADORES DE ASIGNACIÓN Y COMPARACIÓN
  // =========================================================================
  BigInt& operator=(const BigInt& otro) = default;
  bool operator==(const BigInt& otro) const;
  bool operator!=(const BigInt& otro) const;
  bool operator<(const BigInt& otro) const;
  bool operator<=(const BigInt& otro) const;
  bool operator>(const BigInt& otro) const;
  bool operator>=(const BigInt& otro) const;

  // =========================================================================
  // OPERADORES ARITMÉTICOS BÁSICOS
  // =========================================================================
  // Nota de diseño: Se implementa primero la versión con asignación (+=, -=, *=)
  // que modifica el objeto actual, y luego (+, -, *) reutiliza ese código sobre una copia.
  BigInt& operator+=(const BigInt& otro);
  BigInt operator+(const BigInt& otro) const;
  BigInt& operator-=(const BigInt& otro);
  BigInt operator-(const BigInt& otro) const;
  BigInt& operator*=(const BigInt& otro);
  BigInt operator*(const BigInt& otro) const;

  // =========================================================================
  // ALGORITMOS DE MULTIPLICACIÓN AVANZADOS
  // =========================================================================
  // cota_hibrida = 1 por defecto (Karatsuba puro). Si se pasa otro valor con -n,
  // actúa como Karatsuba híbrido.
  BigInt MultiplicarKaratsuba(const BigInt& otro, size_t& llamadas, size_t cota_hibrida = 1) const;

  // Tercer algoritmo opcional (Multiplicación Rusa / Campesina).
  BigInt MultiplicarRusa(const BigInt& otro) const;

  // =========================================================================
  // OPERADORES DE FLUJO (ENTRADA / SALIDA)
  // =========================================================================
  // "friend" permite que estas funciones externas accedan al atributo privado "digitos_".
  friend std::ostream& operator<<(std::ostream& out, const BigInt& numero);
  friend std::istream& operator>>(std::istream& in, BigInt& numero);

 private:
  // Métodos auxiliares internos (encapsulados para que no se llamen desde fuera)
  void EliminarCerosIzquierda();
  void DividirPorDos();
  BigInt DesplazarIzquierda(size_t posiciones) const;
  std::pair<BigInt, BigInt> Dividir(size_t punto_corte) const;

  // REPRESENTACIÓN INTERNA CLAVE:
  // Los dígitos se guardan en Base 10 como caracteres ('0'..'9') en ORDEN INVERSO:
  // Ejemplo: El número 4825 se guarda en digitos_ como "5284":
  //   digitos_[0] = '5' (unidades, 10^0)
  //   digitos_[1] = '2' (decenas,  10^1)
  //   digitos_[2] = '8' (centenas, 10^2)
  //   digitos_[3] = '4' (millares, 10^3)
  // Ventaja: al sumar o multiplicar, los acarreos crecen hacia el final del string (push_back),
  // que es una operación O(1) amortizada, en lugar de insertar al principio que sería O(n).
  std::string digitos_;
};

#endif