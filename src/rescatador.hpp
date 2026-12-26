// Selected coursework excerpts from Adventurers.
// The UGR supplied the Belkan framework and instructional examples.
// These excerpts depend on the framework and omitted teaching-derived code.

// Dijkstra node and ordering predicates (original lines 19-38).
struct NodoR{
  EstadoR estado;
  list<Action> secuencia;
  int coste;
};

struct ComparadorCoste {
  bool operator()(const NodoR &a, const NodoR &b) const {
      return a.coste > b.coste;
  }
};

struct ComparadorEstado {
  bool operator()(const EstadoR &a, const EstadoR &b) const {
    if (a.f != b.f) return a.f < b.f;
    if (a.c != b.c) return a.c < b.c;
    if (a.brujula != b.brujula) return a.brujula < b.brujula;
    return a.zapatillas < b.zapatillas;
}
};

// Agent-specific state members (original lines 63-79).
  Action last_action = IDLE;
  bool tiene_zapatillas = false;
  int giro45Izq = 0;
  int faltaAndar = 0;
  int lastF = -1;
  int lastC = -1;
  int contadorAtasco = 0;
  int turnSrRacha = 0;
  bool sePuedeChocar = false;

  vector<vector<int>> casillasVisitadas;
  bool visitado_inicializado = false;

  bool recargando = false;

  list<Action> plan;
  bool hayPlan = false;
