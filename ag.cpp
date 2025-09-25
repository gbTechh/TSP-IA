#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iostream>
#include <mutex>
#include <random>
#include <stack>
#include <thread>

using namespace std;

// Motor global
mt19937 rng(chrono::high_resolution_clock::now().time_since_epoch().count());

// Función rango
int random_fn(int min_val, int max_val) {
  uniform_int_distribution<int> dist(min_val, max_val);
  return dist(rng);
}

int random_fn2(int minValue, int maxValue) {
  if (minValue > maxValue) {
    std::swap(minValue, maxValue);
  }

  auto now = std::chrono::high_resolution_clock::now();
  std::random_device rd;
  auto timeValue = std::chrono::duration_cast<std::chrono::microseconds>(
                       now.time_since_epoch())
                       .count() +
                   rd();

  long long lastDigits = timeValue % 10000; // 4 dígitos para más variabilidad
  double irrational = (lastDigits % 2 == 0) ? M_PI : M_E;
  double decimalPart = irrational - std::floor(irrational);
  double decimals = decimalPart * 1000000; // 6 decimales

  double product = lastDigits * decimals;
  double range = maxValue - minValue + 1;
  double randomValue = std::fmod(product, range);
  int result = static_cast<int>(std::floor(randomValue)) + minValue;

  if (result < minValue)
    result = minValue;
  if (result > maxValue)
    result = maxValue;

  return result;
}

/// esto es un motor de numeros aleatorios
// uniform_real_distribution<int> dist;

const int bits_x = 7; // 1 inicial para verificar si es negativo o positivo, //6
                      // para dominio hasta 33
const int bits_y = 7;

int num_poblacion = 20; // oficial : 20 invidiuos por poblacion
int generaciones = 100; // oficial : 100 generaciones
double porc_mutacion = 0.05;
double num_elitismo = 0.4;

double funcion(int x, int y) {
  double mul = x * x - y * y + 2 * x * y;
  return 1.0 / (1.0 + mul * mul); // fitness en (0,1]
}
class Individuo {
public:
  int x_value;
  int y_value;
  pair<vector<int>, vector<int>>
      cromosoma; // evaluar para ver si se puede cambiar a bits
  double fitness;
  Individuo() {
    cromosoma.first.resize(
        bits_x); // 6 de x -  6 de y , si sabemos que el dominio es de -33,33
    cromosoma.second.resize(
        bits_x); // 6 de x -  6 de y , si sabemos que el dominio es de -33,33
  }
};

class AlgoGenetico {
public:
  vector<Individuo> poblacion;
  vector<double> promedios_gen;
  vector<Individuo> mejores_gen;

  int aDecimal(vector<int> &cromosoma) {
    int valor = 0;
    for (int i = 1; i < bits_x; i++) {
      valor += cromosoma[i] * pow(2, bits_x - i - 1);
    }
    if (cromosoma[0] == 1)
      return valor * -1;
    return valor;
  }

  vector<int> generateBinary() {
    vector<int> v_cromosomas;
    v_cromosomas.resize(bits_x);
    for (int i = 0; i < bits_x; i++) {
      int bin = random_fn(0, 1);
      if (v_cromosomas[1] == 1 && i != bits_x - 1) {
        bin = 0;
      }
      cout << bin << ", ";
      v_cromosomas[i] = bin;
    }
    cout << "\n";
    return v_cromosomas;
  }

  vector<int> intToBinary(int num, int signo) {
    vector<int> v_cromosoma(bits_x, 0); // Vector de 7 bits inicializado a 0

    // Validar parámetros
    if (num < 0) {
      std::cout << "Error: num debe ser positivo o cero. Usando 0."
                << std::endl;
      num = 0;
    }
    if (signo != 0 && signo != 1) {
      std::cout << "Error: signo debe ser 0 o 1. Usando 0." << std::endl;
      signo = 0;
    }
    num = std::min(num, 33); // Limitar magnitud a 33

    // Asignar signo
    v_cromosoma[0] = signo;

    // Convertir magnitud a binario (de LSB a MSB)
    int index = bits_x - 1;
    int temp = num;
    while (temp > 0 && index > 0) {
      v_cromosoma[index] = temp % 2;
      temp /= 2;
      --index;
    }

    return v_cromosoma;
  }

  Individuo generarIndividuo() {
    Individuo ind;

    int decimalX = random_fn(0, 33);
    int decimalY = random_fn2(0, 33);
    int signox = random_fn2(0, 1);
    int signoy = random_fn(0, 1);

    ind.cromosoma.first = intToBinary(decimalX, signox);
    ind.cromosoma.second = intToBinary(decimalY, signoy);
    signox = signox == 0 ? 1 : -1;
    signoy = signoy == 0 ? 1 : -1;
    ind.x_value = decimalX * signox;
    ind.y_value = decimalY * signoy;

    // cout << "bits de " << ind.x_value << ": ";
    // for (const auto &bit : ind.cromosoma.first) {
    //   cout << bit;
    // }
    // cout << "\n";
    // cout << "bits de " << ind.y_value << ": ";
    // for (const auto &bit : ind.cromosoma.second) {
    //   cout << bit;
    // }
    // cout << "\n";

    // cout << "X: " << ind.x_value << " Y: " << ind.y_value << "\n";
    ind.fitness = funcion(ind.x_value, ind.y_value);
    return ind;
  }

  void crearPoblacion() {
    for (int i = 0; i < num_poblacion; i++) {
      poblacion.push_back(generarIndividuo());
    }
  }

  void selection_pro() { // seleccion por proporcion
    vector<double> v_valores;
    double suma = 0;
    double media = 0;
    for (int i = 0; i < num_poblacion; i++) {
      suma += poblacion[i].fitness;
    }
    media = (double)suma / num_poblacion;

    for (int i = 0; i < num_poblacion; i++) {
      double valorEsperado = (double)poblacion[i].fitness / media;
      int valorActual = round(valorEsperado);
      v_valores.push_back(valorEsperado);
    }

    auto it_max =
        std::max_element(v_valores.begin(), v_valores.end()); // mejor individuo
    auto it_min =
        std::min_element(v_valores.begin(), v_valores.end()); // peor individuo

    if (it_min != v_valores.end() && it_max != v_valores.end()) {
    }
    int idx_max = std::distance(v_valores.begin(), it_max);
    int idx_min = std::distance(v_valores.begin(), it_min);

    poblacion[idx_min] = poblacion[idx_max];

    // agergar el mejor de cada seleccion
    mejores_gen.push_back(poblacion[idx_max]);
    promedios_gen.push_back(media);
  }

  void cross_mutacion(int idx_ind1, int idx_ind2) {
    int num = random_fn(2, 5);
    vector<int> v_cromox1;
    vector<int> v_cromox2;
    vector<int> v_cromoy1;
    vector<int> v_cromoy2;
    pair<vector<int>, vector<int>> cromosoma2;
    for (int i = 0; i < bits_x; i++) {
      if (i < num) {
        v_cromox1.push_back(poblacion[idx_ind1].cromosoma.first[i]);
        v_cromox2.push_back(poblacion[idx_ind2].cromosoma.first[i]);
        v_cromoy1.push_back(poblacion[idx_ind1].cromosoma.second[i]);
        v_cromoy2.push_back(poblacion[idx_ind2].cromosoma.second[i]);
      } else {
        v_cromox1.push_back(poblacion[idx_ind2].cromosoma.first[i]);
        v_cromox2.push_back(poblacion[idx_ind1].cromosoma.first[i]);
        v_cromoy1.push_back(poblacion[idx_ind2].cromosoma.second[i]);
        v_cromoy2.push_back(poblacion[idx_ind1].cromosoma.second[i]);
      }
    }
    poblacion[idx_ind1].cromosoma.first = v_cromox1;
    poblacion[idx_ind1].cromosoma.second = v_cromoy1;
    poblacion[idx_ind2].cromosoma.first = v_cromox2;
    poblacion[idx_ind2].cromosoma.second = v_cromoy2;

    updateDecimals();
  }

  void updateDecimals() {
    for (int i = 0; i < poblacion.size(); i++) {
      int decimalX = aDecimal(poblacion[i].cromosoma.first);
      int decimalY = aDecimal(poblacion[i].cromosoma.second);
      poblacion[i].x_value = decimalX;
      poblacion[i].y_value = decimalY;
      poblacion[i].fitness =
          funcion(poblacion[i].x_value, poblacion[i].y_value);
    }
  }

  void mutacion() {
    // Paso 1: Realizar el cruce
    for (int i = 0; i < poblacion.size() / 2; i++) {
      cross_mutacion(i, poblacion.size() - 1 - i);
    }

    // Paso 2: Aplicar mutación a un subconjunto de individuos
    uniform_real_distribution<double> prob_dist(0, 1);
    uniform_int_distribution<int> idx_dist(0, num_poblacion - 1);
    int num_to_mutate =
        static_cast<int>(num_poblacion * 0.2); // 20% de la población

    for (int i = 0; i < num_to_mutate; ++i) {
      int idx = idx_dist(rng);
      Individuo &ind = poblacion[idx];

      // Mutar cada bit con probabilidad porc_mutacion
      for (int j = 0; j < bits_x; ++j) {
        if (prob_dist(rng) < porc_mutacion) {
          ind.cromosoma.first[j] =
              1 - ind.cromosoma.first[j]; // Invertir bit de x
          ind.cromosoma.second[j] =
              1 - ind.cromosoma.second[j]; // Invertir bit de y
        }
      }

      // Actualizar valores y fitness después de la mutación
      ind.x_value = aDecimal(ind.cromosoma.first);
      ind.x_value = std::max(-33, std::min(33, ind.x_value)); // Corregir rango
      ind.y_value = aDecimal(ind.cromosoma.second);
      ind.y_value = std::max(-33, std::min(33, ind.y_value)); // Corregir rango
      ind.fitness = funcion(ind.x_value, ind.y_value);
    }
  }
};

int main() {
  AlgoGenetico ag;

  ag.crearPoblacion();
  for (int g = 0; g < generaciones; g++) {
    for (int i = 0; i < ag.poblacion.size(); i++) {
      cout << "*****INDIVIDUO [" << i << "]****\n";
      cout << "X: " << ag.poblacion[i].x_value
           << " Y: " << ag.poblacion[i].y_value
           << " Fitness: " << ag.poblacion[i].fitness << "\n";
    }
    ag.selection_pro();
    ag.mutacion();
  }

  cout << "****MEJORES GEN****\n";
  for (const auto &elem : ag.mejores_gen) {
    cout << "X: " << elem.x_value << " Y: " << elem.y_value << "\n";
  }

  // Exportar datos a archivo TXT
  ofstream outFile("ag_data.txt");
  if (outFile.is_open()) {
    for (int g = 0; g < generaciones; g++) {
      double avg_fitness = ag.promedios_gen[g]; // Promedio de la generación
      double best_fitness =
          ag.mejores_gen[g].fitness; // Mejor fitness de la generación
      outFile << g << " " << avg_fitness << " " << best_fitness << "\n";
    }
    outFile.close();
    cout << "Datos exportados a ag_data.txt\n";
  } else {
    cout << "Error al abrir el archivo ag_data.txt\n";
  }

  return 0; // Añadido para buena práctica
}