// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica: Divide y Vencerás - Multiplicación de Enteros Grandes (Karatsuba)
// Autor: Giuseppe Fuentes Moreno
// Correo: alu0101644080@ull.edu.es
// Fecha: 15/12/2026
// Archivo: main_multbigint.cc

#include "big_int.h"
#include <chrono>   // Librería estándar de C++11 para medir tiempos de ejecución con alta precisión
#include <iomanip>  // Para formatear los decimales del tiempo (std::fixed, std::setprecision)

// Enumeración fuertemente tipada (enum class de C++11) para representar de forma clara
// y sin "números mágicos" cuál de los 3 algoritmos ha elegido el usuario.
enum class AlgoritmoMultiplicacion {
  kKaratsuba,
  kClasica,
  kRusa
};

int main(int argc, char* argv[]) {
  // Comprobación rápida de ayuda antes de parsear nada más.
  if (argc == 2 && std::string{argv[1]} == "--help") {
    MostrarAyuda();
    return 0;
  }

  // Variables de configuración por defecto (si no se pasan flags, usa Karatsuba puro sin tiempo)
  AlgoritmoMultiplicacion algoritmo{AlgoritmoMultiplicacion::kKaratsuba};
  bool mostrar_tiempo{false};
  bool modo_aleatorio{false};
  size_t cota_hibrida{1};
  size_t num_digitos_aleatorios{0};

  // =========================================================================
  // 1. PARSEO DE ARGUMENTOS DE LÍNEA DE COMANDOS
  // =========================================================================
  for (int i{1}; i < argc; ++i) {
    std::string arg{argv[i]};

    if (arg == "-k") {
      algoritmo = AlgoritmoMultiplicacion::kKaratsuba;
    } else if (arg == "-m") {
      algoritmo = AlgoritmoMultiplicacion::kClasica;
    } else if (arg == "-c") {
      algoritmo = AlgoritmoMultiplicacion::kRusa;
    } else if (arg == "-t") {
      mostrar_tiempo = true;
    } else if (arg == "-n") {
      // El flag -n requiere un argumento adicional justo detrás (argv[i + 1]).
      if (i + 1 >= argc) {
        std::cerr << "Error: La opcion -n requiere un valor de cota.\n";
        MostrarUso();
        return 1;
      }
      try {
        // ++i avanza el índice del bucle para consumir el número y no tratarlo como otro flag.
        int valor{std::stoi(argv[++i])};
        if (valor < 1) {
          throw std::invalid_argument("Cota menor que 1");
        }
        cota_hibrida = static_cast<size_t>(valor);
      } catch (const std::exception&) {
        std::cerr << "Error: La cota de -n debe ser un entero positivo (>= 1).\n";
        return 1;
      }
    } else if (arg == "-r") {
      // Igual que -n, el flag -r necesita el número de dígitos en la siguiente posición.
      if (i + 1 >= argc) {
        std::cerr << "Error: La opcion -r requiere el numero de digitos.\n";
        MostrarUso();
        return 1;
      }
      try {
        int valor{std::stoi(argv[++i])};
        if (valor < 1) {
          throw std::invalid_argument("Digitos menor que 1");
        }
        modo_aleatorio = true;
        num_digitos_aleatorios = static_cast<size_t>(valor);
      } catch (const std::exception&) {
        std::cerr << "Error: El numero de digitos de -r debe ser un entero positivo.\n";
        return 1;
      }
    } else {
      // Cualquier parámetro desconocido aborta la ejecución informando al usuario.
      std::cerr << "Error: Opcion no reconocida '" << arg << "'.\n";
      MostrarUso();
      return 1;
    }
  }

  // =========================================================================
  // 2. OBTENCIÓN DE LOS OPERANDOS (ENTRADA ESTÁNDAR O ALEATORIOS)
  // =========================================================================
  BigInt factor_x;
  BigInt factor_y;

  try {
    if (modo_aleatorio) {
      // Si se pasó -r <digitos>, generamos ambos operandos en memoria.
      factor_x = BigInt::GenerarAleatorio(num_digitos_aleatorios);
      factor_y = BigInt::GenerarAleatorio(num_digitos_aleatorios);
    } else {
      // En modo normal, leemos dos BigInt desde std::cin (funciona tanto tecleando
      // en consola como redirigiendo ficheros con "cat n1.dat n2.dat | ./multbigint").
      if (!(std::cin >> factor_x >> factor_y)) {
        std::cerr << "Error: Se esperaban dos numeros enteros positivos en la entrada estandar.\n";
        return 1;
      }
    }
  } catch (const std::exception& e) {
    // Captura si el usuario introdujo letras o símbolos no numéricos en std::cin.
    std::cerr << "Error al leer los operandos: " << e.what() << "\n";
    return 1;
  }

  // =========================================================================
  // 3. EJECUCIÓN DEL ALGORITMO Y MEDICIÓN DE TIEMPO
  // =========================================================================
  BigInt resultado;
  
  // Tomamos la marca de tiempo JUSTO ANTES de multiplicar (excluyendo lectura/generación).
  auto inicio{std::chrono::high_resolution_clock::now()};

  switch (algoritmo) {
    case AlgoritmoMultiplicacion::kKaratsuba:
      resultado = factor_x.MultiplicarKaratsuba(factor_y, cota_hibrida);
      break;
    case AlgoritmoMultiplicacion::kClasica:
      resultado = factor_x * factor_y;
      break;
    case AlgoritmoMultiplicacion::kRusa:
      resultado = factor_x.MultiplicarRusa(factor_y);
      break;
  }

  // Tomamos la marca de tiempo JUSTO DESPUÉS de terminar el algoritmo.
  auto fin{std::chrono::high_resolution_clock::now()};
  
  // Calculamos la diferencia convertida a milisegundos con decimales (double).
  std::chrono::duration<double, std::milli> duracion_ms{fin - inicio};

  // =========================================================================
  // 4. EMISIÓN DE RESULTADOS
  // =========================================================================
  // Primero imprimimos siempre el resultado puro (requisito indispensable para que
  // "diff - n1_x_n2.dat" funcione sin fallos cuando no se pasa -t).
  std::cout << resultado << "\n";

  // Si el usuario pidió medir el tiempo (-t), lo imprimimos en la línea siguiente.
  if (mostrar_tiempo) {
    std::cout << std::fixed << std::setprecision(4)
              << "Tiempo de ejecucion: " << duracion_ms.count() << " ms\n";
  }

  return 0;
}