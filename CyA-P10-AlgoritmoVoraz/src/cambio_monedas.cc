// Universidad de La Laguna
// Escuela Superior de Ingeniería y Tecnología
// Grado en Ingeniería Informática
// Asignatura: Computabilidad y Algoritmia
// Curso: 2º
// Práctica: Algoritmos Voraces - Problema del Cambio de Monedas
// Autor: Giuseppe Fuentes Moreno
// Correo: alu0101644080@ull.edu.es
// Fecha: 14/12/2026
// Archivo: cambio_monedas.cc
// Descripción: Contiene la implementación de los métodos de la clase CambioMonedas,
//              incluyendo el algoritmo voraz clásico (explorando desde la última
//              moneda seleccionada) y el algoritmo voraz óptimo O(m), así como
//              las opciones de billetes y salida agrupada.

#include "cambio_monedas.h"

/**
 * @brief Constructor de la clase CambioMonedas.
 * 
 * Configura los modos de ejecución (uso de billetes, formato de salida agrupado
 * y selección de algoritmo óptimo O(m)) e inicializa el conjunto de candidatos.
 * 
 * @param incluir_billetes Indica si se incluyen billetes de Euro además de monedas.
 * @param formato_agrupado Indica si la salida agrupa monedas repetidas (ej. 3x2€).
 * @param modo_optimo Indica si se utiliza el algoritmo alternativo de orden O(m).
 */
CambioMonedas::CambioMonedas(bool incluir_billetes, bool formato_agrupado, bool modo_optimo)
    : incluir_billetes_{incluir_billetes},
      formato_agrupado_{formato_agrupado},
      modo_optimo_{modo_optimo} {
  InicializarCandidatos();
}

/**
 * @brief Inicializa el conjunto de candidatos ordenado de mayor a menor valor.
 * 
 * Carga en el vector de candidatos los valores en céntimos y su representación
 * textual correspondiente al sistema monetario de la Eurozona.
 */
void CambioMonedas::InicializarCandidatos() {
  candidatos_.clear();

  if (incluir_billetes_) {
    candidatos_.emplace_back(Denominacion{50000, "500€"});
    candidatos_.emplace_back(Denominacion{20000, "200€"});
    candidatos_.emplace_back(Denominacion{10000, "100€"});
    candidatos_.emplace_back(Denominacion{5000, "50€"});
    candidatos_.emplace_back(Denominacion{2000, "20€"});
    candidatos_.emplace_back(Denominacion{1000, "10€"});
    candidatos_.emplace_back(Denominacion{500, "5€"});
  }

  candidatos_.emplace_back(Denominacion{200, "2€"});
  candidatos_.emplace_back(Denominacion{100, "1€"});
  candidatos_.emplace_back(Denominacion{50, "50¢"});
  candidatos_.emplace_back(Denominacion{20, "20¢"});
  candidatos_.emplace_back(Denominacion{10, "10¢"});
  candidatos_.emplace_back(Denominacion{5, "5¢"});
  candidatos_.emplace_back(Denominacion{2, "2¢"});
  candidatos_.emplace_back(Denominacion{1, "1¢"});
}

/**
 * @brief Orquestador que calcula el cambio para una cantidad dada en euros.
 * 
 * Convierte la cantidad real a céntimos enteros para evitar errores de precisión
 * en coma flotante, limpia resultados previos y delega el cálculo al algoritmo
 * voraz correspondiente según la configuración de la clase.
 * 
 * @param cantidad_euros Cantidad monetaria total a devolver en euros.
 */
void CambioMonedas::CalcularCambio(double cantidad_euros) {
  solucion_.clear();
  total_monedas_ = 0;

  int objetivo_centimos{static_cast<int>(std::round(cantidad_euros * 100.0))};

  if (objetivo_centimos <= 0) {
    return;
  }

  if (modo_optimo_) {
    AlgoritmoVorazOptimo(objetivo_centimos);
  } else {
    AlgoritmoVorazClasico(objetivo_centimos);
  }
}

/**
 * @brief Implementación del algoritmo voraz clásico para el cambio de monedas.
 * 
 * Explora el conjunto de candidatos manteniendo un índice sobre la última moneda
 * seleccionada para evitar reiniciar la búsqueda desde el principio en cada paso.
 * Selecciona la moneda de mayor valor factible que no supere la suma restante.
 * 
 * @param objetivo_centimos Cantidad total a alcanzar expresada en céntimos.
 */
void CambioMonedas::AlgoritmoVorazClasico(int objetivo_centimos) {
  int suma_actual{0};
  size_t indice_candidato{0};

  while (suma_actual < objetivo_centimos && indice_candidato < candidatos_.size()) {
    const Denominacion& candidata{candidatos_[indice_candidato]};

    if (suma_actual + candidata.valor_centimos <= objetivo_centimos) {
      suma_actual += candidata.valor_centimos;
      RegistrarMoneda(candidata, 1);
    } else {
      ++indice_candidato;
    }
  }
}

/**
 * @brief Implementación del algoritmo voraz alternativo con complejidad O(m).
 * 
 * Recorre una única vez los m tipos de monedas disponibles (de mayor a menor),
 * calculando directamente mediante división entera cuántas unidades de cada
 * denominación caben en el importe pendiente.
 * 
 * @param objetivo_centimos Cantidad total a alcanzar expresada en céntimos.
 */
void CambioMonedas::AlgoritmoVorazOptimo(int objetivo_centimos) {
  int restante{objetivo_centimos};

  for (const auto& candidata : candidatos_) {
    if (restante == 0) {
      break;
    }

    int num_monedas{restante / candidata.valor_centimos};
    if (num_monedas > 0) {
      RegistrarMoneda(candidata, num_monedas);
      restante %= candidata.valor_centimos;
    }
  }
}

/**
 * @brief Añade una denominación y su cantidad a la lista de solución.
 * 
 * Si la denominación ya se encuentra al final de la lista de soluciones,
 * incrementa su contador; en caso contrario, inserta un nuevo nodo.
 * 
 * @param candidata Denominación monetaria seleccionada.
 * @param cantidad Número de unidades de dicha denominación a registrar.
 */
void CambioMonedas::RegistrarMoneda(const Denominacion& candidata, int cantidad) {
  total_monedas_ += cantidad;

  if (!solucion_.empty() && solucion_.back().moneda.valor_centimos == candidata.valor_centimos) {
    solucion_.back().cantidad += cantidad;
  } else {
    solucion_.emplace_back(ItemSolucion{candidata, cantidad});
  }
}

/**
 * @brief Sobrecarga del operador de inserción para imprimir la solución.
 * 
 * Formatea el conjunto de monedas (de manera individual o agrupada según el flag -e)
 * y muestra el recuento total de piezas utilizadas.
 * 
 * @param out Flujo de salida (ej. std::cout).
 * @param cambio Objeto constante de la clase CambioMonedas.
 * @return std::ostream& Referencia al flujo de salida modificado.
 */
std::ostream& operator<<(std::ostream& out, const CambioMonedas& cambio) {
  out << "Solución: {";
  bool primero{true};

  for (const auto& item : cambio.solucion_) {
    if (cambio.formato_agrupado_) {
      if (!primero) {
        out << ", ";
      }
      if (item.cantidad > 1) {
        out << item.cantidad << "×";
      }
      out << item.moneda.etiqueta;
      primero = false;
    } else {
      for (int i{0}; i < item.cantidad; ++i) {
        if (!primero) {
          out << ", ";
        }
        out << item.moneda.etiqueta;
        primero = false;
      }
    }
  }

  out << "}\n";
  out << "Total monedas: " << cambio.total_monedas_ << "\n";
  return out;
}

/**
 * @brief Muestra el modo correcto de ejecución del programa.
 */
void MostrarUso() {
  std::cout << "Modo de uso: ./monedas [-e] [-b] [-o] <n>\n"
            << "Pruebe './monedas --help' para mas informacion.\n";
}

/**
 * @brief Muestra la ayuda detallada del programa y sus opciones.
 */
void MostrarAyuda() {
  std::cout << "Resolucion del Problema del Cambio de Monedas mediante Algoritmos Voraces.\n\n"
            << "USO:\n"
            << "  ./monedas [OPCIONES] <n>\n\n"
            << "PARAMETROS:\n"
            << "  <n>       Cantidad monetaria en euros (numero real positivo, ej. 7.98).\n\n"
            << "OPCIONES:\n"
            << "  -e        Devuelve el cambio agrupando y contando las monedas de cada tipo (ej. 3x2€).\n"
            << "  -b        Incluye billetes de curso legal (5€, 10€, 20€, 50€, 100€, 200€, 500€).\n"
            << "  -o        Utiliza el algoritmo voraz alternativo con complejidad O(m).\n"
            << "  --help    Muestra esta ayuda.\n";
}