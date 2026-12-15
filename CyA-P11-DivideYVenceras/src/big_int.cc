// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica: Divide y Vencerás - Multiplicación de Enteros Grandes (Karatsuba)
// Autor: Giuseppe Fuentes Moreno
// Correo: alu0101644080@ull.edu.es
// Fecha: 15/12/2026
// Archivo: big_int.cc

#include "big_int.h"

/**
 * @brief Constructor a partir de un entero sin signo (unsigned long long).
 */
BigInt::BigInt(unsigned long long numero) {
  // Usamos do-while para que si numero == 0, al menos se inserte un '0'.
  do {
    // numero % 10 extrae el último dígito (unidades).
    // Sumarle '0' convierte el entero (ej. 5) en su código ASCII ('5').
    digitos_.push_back(static_cast<char>('0' + (numero % 10)));
    // Dividimos entre 10 para descartar el dígito ya extraído.
    numero /= 10;
  } while (numero > 0);
}

/**
 * @brief Constructor a partir de una cadena de texto en formato decimal normal.
 */
BigInt::BigInt(const std::string& cadena) {
  // Si nos pasan una cadena vacía "", asumimos que representa el 0.
  if (cadena.empty()) {
    digitos_ = "0";
    return;
  }

  // Reservamos memoria de antemano para evitar realojamientos dinámicos.
  digitos_.reserve(cadena.size());

  // Recorremos la cadena de entrada DE DERECHA A IZQUIERDA (desde size-1 hasta 0)
  // para guardar los dígitos invertidos en digitos_.
  for (int i{static_cast<int>(cadena.size()) - 1}; i >= 0; --i) {
    // Validamos que cada carácter sea realmente un dígito entre '0' y '9'.
    if (!std::isdigit(static_cast<unsigned char>(cadena[i]))) {
      throw std::invalid_argument("La cadena contiene caracteres no numericos.");
    }
    digitos_.push_back(cadena[i]);
  }

  // Si el usuario introdujo "00045", internamente quedó "54000".
  // Este método limpia los ceros sobrantes del final dejando "54" (que es 45).
  EliminarCerosIzquierda();
}

/**
 * @brief Constructor desde puntero a char (estilo C).
 */
BigInt::BigInt(const char* cadena) {
  if (cadena == nullptr) {
    digitos_ = "0";
  } else {
    // Reutilizamos el constructor de std::string para no duplicar código.
    *this = BigInt(std::string(cadena));
  }
}

/**
 * @brief Limpia los ceros no significativos.
 * Como el número está invertido, los ceros "a la izquierda" del número real
 * están al FINAL del string digitos_ (en .back()).
 */
void BigInt::EliminarCerosIzquierda() {
  // Dejamos siempre al menos 1 carácter (digitos_.size() > 1) para no borrar
  // el propio número "0".
  while (digitos_.size() > 1 && digitos_.back() == '0') {
    digitos_.pop_back();
  }
}

/**
 * @brief Divide el número entre 2 (operación auxiliar para la Multiplicación Rusa).
 * Simula la división manual clásica de primaria, pero empezando desde el dígito
 * más significativo (el final del string digitos_) hacia el menos significativo (índice 0).
 */
void BigInt::DividirPorDos() {
  int acarreo{0};  // Guarda el resto (0 o 1) de dividir la cifra anterior entre 2.

  for (int i{static_cast<int>(digitos_.size()) - 1}; i >= 0; --i) {
    // Si la cifra anterior fue impar (acarreo == 1), sumamos 10 a la cifra actual.
    int actual{(digitos_[i] - '0') + acarreo * 10};
    digitos_[i] = static_cast<char>('0' + (actual / 2));  // Cociente
    acarreo = actual % 2;                                 // Resto para la siguiente cifra
  }
  // Si el primer dígito era '1' (ej. 14 / 2 = 07), limpiamos ese cero inicial.
  EliminarCerosIzquierda();
}

/**
 * @brief Genera un BigInt positivo aleatorio de exactamente num_digitos cifras.
 */
BigInt BigInt::GenerarAleatorio(size_t num_digitos) {
  if (num_digitos == 0) {
    return BigInt(0ULL);
  }

  // Configuración del generador Mersenne Twister (estándar moderno de C++11).
  std::random_device semilla;
  std::mt19937 generador(semilla());
  std::uniform_int_distribution<int> dist_digito(0, 9);   // Para cifras intermedias/bajas
  std::uniform_int_distribution<int> dist_primero(1, 9);  // Para la cifra más alta (no puede ser 0)

  BigInt resultado;
  resultado.digitos_.clear();  // Limpiamos el '0' inicial por defecto
  resultado.digitos_.reserve(num_digitos);

  // Generamos las primeras (num_digitos - 1) posiciones (unidades, decenas, etc.)
  for (size_t i{0}; i < num_digitos - 1; ++i) {
    resultado.digitos_.push_back(static_cast<char>('0' + dist_digito(generador)));
  }
  // La última posición del string es la cifra más significativa: debe estar en [1..9]
  // para garantizar que el número tenga exactamente la longitud pedida.
  resultado.digitos_.push_back(static_cast<char>('0' + dist_primero(generador)));

  return resultado;
}

// =========================================================================
// OPERADORES DE COMPARACIÓN
// =========================================================================

bool BigInt::operator==(const BigInt& otro) const {
  // Al no haber ceros a la izquierda, dos números son iguales si y solo si
  // sus cadenas internas son idénticas.
  return digitos_ == otro.digitos_;
}

bool BigInt::operator!=(const BigInt& otro) const {
  return !(*this == otro);
}

bool BigInt::operator<(const BigInt& otro) const {
  // 1. Si tienen distinta cantidad de dígitos, el más corto es estrictamente menor.
  if (digitos_.size() != otro.digitos_.size()) {
    return digitos_.size() < otro.digitos_.size();
  }
  // 2. Si miden lo mismo, comparamos desde el dígito más significativo (final del string)
  // hacia abajo hasta encontrar la primera cifra diferente.
  for (int i{static_cast<int>(digitos_.size()) - 1}; i >= 0; --i) {
    if (digitos_[i] != otro.digitos_[i]) {
      return digitos_[i] < otro.digitos_[i];
    }
  }
  return false;  // Son iguales
}

bool BigInt::operator<=(const BigInt& otro) const {
  return *this < otro || *this == otro;
}

bool BigInt::operator>(const BigInt& otro) const {
  return !(*this <= otro);
}

bool BigInt::operator>=(const BigInt& otro) const {
  return !(*this < otro);
}

// =========================================================================
// SUMA Y RESTA
// =========================================================================

/**
 * @brief Suma dos BigInt dígito a dígito (complejidad O(n)).
 */
BigInt& BigInt::operator+=(const BigInt& otro) {
  int acarreo{0};
  size_t max_len{std::max(digitos_.size(), otro.digitos_.size())};
  // Igualamos tamaños rellenando con '0' al final (izquierda real) si hace falta.
  digitos_.resize(max_len, '0');

  for (size_t i{0}; i < max_len; ++i) {
    // Convertimos el carácter a entero restando '0' y sumamos el acarreo previo.
    int suma{(digitos_[i] - '0') + acarreo};
    if (i < otro.digitos_.size()) {
      suma += (otro.digitos_[i] - '0');
    }
    acarreo = suma / 10;                                    // Decena que nos llevamos
    digitos_[i] = static_cast<char>('0' + (suma % 10));     // Unidad que se queda
  }

  // Si tras sumar las últimas cifras queda un acarreo (ej. 99 + 1 = 100), añadimos un dígito.
  if (acarreo > 0) {
    digitos_.push_back(static_cast<char>('0' + acarreo));
  }
  return *this;
}

BigInt BigInt::operator+(const BigInt& otro) const {
  BigInt copia{*this};
  copia += otro;
  return copia;
}

/**
 * @brief Resta dos BigInt dígito a dígito (complejidad O(n)).
 */
BigInt& BigInt::operator-=(const BigInt& otro) {
  // Nuestra clase solo modela enteros positivos, así que protegemos contra negativos.
  if (*this < otro) {
    throw std::underflow_error("Resultado negativo no soportado en BigInt positivo.");
  }

  int prestamo{0};  // Lo que "pedimos prestado" a la siguiente columna cuando la resta da < 0.
  for (size_t i{0}; i < digitos_.size(); ++i) {
    int resta{(digitos_[i] - '0') - prestamo};
    if (i < otro.digitos_.size()) {
      resta -= (otro.digitos_[i] - '0');
    }
    if (resta < 0) {
      resta += 10;   // Sumamos 10 (una decena de la columna siguiente)
      prestamo = 1;  // Marcamos que debemos 1 en la siguiente iteración
    } else {
      prestamo = 0;
    }
    digitos_[i] = static_cast<char>('0' + resta);
  }

  // Ej: 1000 - 999 = 0001 -> limpiamos los ceros sobrantes para dejar "1".
  EliminarCerosIzquierda();
  return *this;
}

BigInt BigInt::operator-(const BigInt& otro) const {
  BigInt copia{*this};
  copia -= otro;
  return copia;
}

// =========================================================================
// MULTIPLICACIÓN CLÁSICA O(n^2)
// =========================================================================

/**
 * @brief Multiplicación tradicional escolar (algoritmo base de GeeksforGeeks).
 * Complejidad temporal: O(n * m), es decir, O(n^2) para números de n dígitos.
 */
BigInt& BigInt::operator*=(const BigInt& otro) {
  // Caso trivial: cualquier número multiplicado por 0 es 0.
  if (EsCero() || otro.EsCero()) {
    digitos_ = "0";
    return *this;
  }

  size_t n{digitos_.size()};
  size_t m{otro.digitos_.size()};
  // El producto de un número de n cifras por otro de m cifras tiene como máximo n + m cifras.
  std::vector<int> producto(n + m, 0);

  // Doble bucle: multiplica cada dígito i del primer número por cada dígito j del segundo
  // y acumula el resultado sin acarreos en la posición (i + j).
  for (size_t i{0}; i < n; ++i) {
    for (size_t j{0}; j < m; ++j) {
      producto[i + j] += (digitos_[i] - '0') * (otro.digitos_[j] - '0');
    }
  }

  // Segunda pasada: normalizamos el vector propagando todos los acarreos en base 10.
  int acarreo{0};
  digitos_.resize(n + m);
  for (size_t i{0}; i < n + m; ++i) {
    int total{producto[i] + acarreo};
    acarreo = total / 10;
    digitos_[i] = static_cast<char>('0' + (total % 10));
  }

  EliminarCerosIzquierda();
  return *this;
}

BigInt BigInt::operator*(const BigInt& otro) const {
  BigInt copia{*this};
  copia *= otro;
  return copia;
}

// =========================================================================
// HERRAMIENTAS Y ALGORITMO DE KARATSUBA (DIVIDE Y VENCERÁS)
// =========================================================================

/**
 * @brief Multiplica el número por 10^posiciones.
 * Como los dígitos están invertidos (unidades en índice 0), añadir ceros a la
 * derecha del número real equivale a insertar caracteres '0' al INICIO del string.
 */
BigInt BigInt::DesplazarIzquierda(size_t posiciones) const {
  if (EsCero() || posiciones == 0) {
    return *this;
  }
  BigInt resultado{*this};
  resultado.digitos_.insert(0, posiciones, '0');
  return resultado;
}

/**
 * @brief Divide un número x en dos mitades: x = x1 * 10^punto_corte + x0.
 * - x0 (parte baja): los primeros 'punto_corte' dígitos (índices 0 .. punto_corte-1).
 * - x1 (parte alta): los dígitos restantes (índices punto_corte .. fin).
 */
std::pair<BigInt, BigInt> BigInt::Dividir(size_t punto_corte) const {
  BigInt baja;
  BigInt alta;

  // Si un número es más corto que el punto de corte (ej. multiplicar un número de
  // 10 dígitos por uno de 3 dígitos, punto_corte = 5), la parte alta del corto es 0.
  if (punto_corte >= digitos_.size()) {
    baja.digitos_ = digitos_;
    alta.digitos_ = "0";
  } else {
    // Extraemos las dos subcadenas directamente usando std::string::substr
    baja.digitos_ = digitos_.substr(0, punto_corte);
    baja.EliminarCerosIzquierda();  // Por si había ceros justo en el corte (ej. 12005 -> alta=12, baja=005 -> 5)

    alta.digitos_ = digitos_.substr(punto_corte);
    alta.EliminarCerosIzquierda();
  }

  return {alta, baja};
}

/**
 * @brief Algoritmo de Karatsuba (Divide y Vencerás) con soporte híbrido.
 * Complejidad temporal: T(n) = 3*T(n/2) + O(n) => O(n^(log2(3))) ≈ O(n^1.585).
 */
BigInt BigInt::MultiplicarKaratsuba(const BigInt& otro, size_t cota_hibrida) const {
  // Caso base trivial: si alguno es 0, devolvemos 0 inmediatamente.
  if (EsCero() || otro.EsCero()) {
    return BigInt(0ULL);
  }

  // Tomamos el tamaño del operando más largo para dividir ambos por la misma potencia 10^mitad.
  size_t max_digitos{std::max(digitos_.size(), otro.digitos_.size())};

  // CASO BASE DE LA RECURSIÓN:
  // - En Karatsuba estándar (cota_hibrida == 1), para cuando ambos tienen 1 dígito.
  // - En Karatsuba híbrido (-n <cota>), para cuando el tamaño baja hasta <cota>
  //   y resuelve el subproblema con la multiplicación clásica O(n^2) (más rápida
  //   en tamaños pequeños al evitar la sobrecarga de llamadas recursivas y copias).
  if (max_digitos <= cota_hibrida) {
    return (*this) * otro;
  }

  // Punto de corte m = floor(n / 2)
  size_t mitad{max_digitos / 2};

  // 1. DIVIDIR: descomponemos x = x1*10^m + x0  e  y = y1*10^m + y0
  auto partes_x{Dividir(mitad)};
  auto partes_y{otro.Dividir(mitad)};

  const BigInt& x1{partes_x.first};   // Mitad alta de x
  const BigInt& x0{partes_x.second};  // Mitad baja de x
  const BigInt& y1{partes_y.first};   // Mitad alta de y
  const BigInt& y0{partes_y.second};  // Mitad baja de y

  // 2. CONQUISTAR (3 llamadas recursivas en lugar de las 4 del método tradicional):
  //    - z2 = x1 * y1  (coeficiente de 10^(2m))
  //    - z0 = x0 * y0  (término independiente)
  //    - z1 = (x1 + x0)*(y1 + y0) - z2 - z0  (truco de Gauss/Karatsuba: equivale a x1*y0 + x0*y1)
  BigInt z2{x1.MultiplicarKaratsuba(y1, cota_hibrida)};
  BigInt z0{x0.MultiplicarKaratsuba(y0, cota_hibrida)};
  BigInt z1{(x1 + x0).MultiplicarKaratsuba(y1 + y0, cota_hibrida) - z2 - z0};

  // 3. COMBINAR: reconstruimos el resultado final = z2 * 10^(2m) + z1 * 10^m + z0
  return z2.DesplazarIzquierda(2 * mitad) + z1.DesplazarIzquierda(mitad) + z0;
}

// =========================================================================
// TERCER ALGORITMO OPCIONAL: MULTIPLICACIÓN RUSA
// =========================================================================

/**
 * @brief Algoritmo de Multiplicación Rusa (Campesina / Duplicación y Mediación).
 * Fundamento matemático: a * b = (a/2)*(2b) si a es par, o (a/2)*(2b) + b si a es impar.
 */
BigInt BigInt::MultiplicarRusa(const BigInt& otro) const {
  if (EsCero() || otro.EsCero()) {
    return BigInt(0ULL);
  }

  BigInt multiplicando{*this};
  BigInt multiplicador{otro};
  BigInt acumulado{0ULL};

  // Optimización: ponemos siempre el número más pequeño en "multiplicando"
  // para que llegue a 0 en el menor número posible de divisiones entre 2.
  if (multiplicador < multiplicando) {
    std::swap(multiplicando, multiplicador);
  }

  // En cada iteración:
  // - Si el multiplicando es impar, sumamos el multiplicador actual al resultado.
  // - Dividimos el multiplicando entre 2 (mediación).
  // - Multiplicamos el multiplicador por 2 sumándolo consigo mismo (duplicación).
  while (!multiplicando.EsCero()) {
    if (multiplicando.EsImpar()) {
      acumulado += multiplicador;
    }
    multiplicando.DividirPorDos();
    if (!multiplicando.EsCero()) {
      multiplicador += multiplicador;
    }
  }

  return acumulado;
}

// =========================================================================
// OPERADORES DE ENTRADA Y SALIDA
// =========================================================================

/**
 * @brief Imprime el número en orden legible (del dígito más significativo al menos).
 */
std::ostream& operator<<(std::ostream& out, const BigInt& numero) {
  for (int i{static_cast<int>(numero.digitos_.size()) - 1}; i >= 0; --i) {
    out << numero.digitos_[i];
  }
  return out;
}

/**
 * @brief Lee un BigInt desde un flujo de entrada (corregido respecto a GeeksforGeeks).
 */
std::istream& operator>>(std::istream& in, BigInt& numero) {
  std::string lectura;
  // Leemos una palabra/token (se detiene en espacios o saltos de línea).
  if (in >> lectura) {
    // Invocamos al constructor de std::string, que valida e invierte los dígitos.
    numero = BigInt(lectura);
  }
  return in;
}

void MostrarUso() {
  std::cerr << "Modo de uso: ./multbigint [-k | -m | -c] [-t] [-n <cota>] [-r <digitos>]\n"
            << "Pruebe './multbigint --help' para mas informacion.\n";
}

void MostrarAyuda() {
  std::cout << "Multiplicacion de enteros positivos grandes (Divide y Venceras - Karatsuba).\n\n"
            << "USO:\n"
            << "  ./multbigint [OPCIONES]\n\n"
            << "ENTRADA ESTANDAR (si no se usa -r):\n"
            << "  Lee dos numeros enteros positivos grandes, cada uno en una linea.\n\n"
            << "OPCIONES:\n"
            << "  -k            Utiliza el algoritmo de Karatsuba (opcion por defecto).\n"
            << "  -m            Utiliza la multiplicacion clasica O(n^2) (operador *).\n"
            << "  -c            Utiliza el algoritmo alternativo de Multiplicacion Rusa.\n"
            << "  -t            Muestra en la linea siguiente al resultado el tiempo de ejecucion.\n"
            << "  -n <cota>     Activa Karatsuba hibrido: usa operador * cuando los digitos <= <cota>.\n"
            << "  -r <digitos>  Genera aleatoriamente dos numeros de <digitos> cifras cada uno.\n"
            << "  --help        Muestra esta ayuda.\n";
}