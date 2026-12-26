// Selected coursework excerpts from Adventurers.
// The UGR supplied the Belkan framework and instructional examples.
// These excerpts depend on the framework and omitted teaching-derived code.

// A* node and priority ordering (original lines 25-34).
struct NodoAEstrella {
  EstadoA estado;
  list<Action> plan;
  int g; // Accumulated energy cost.
  int f; // Estimated total cost (g + h).

  bool operator>(const NodoAEstrella &n) const {
      return f > n.f;
  }
};

// Agent-specific state members (original lines 58-76).
  Action last_action = IDLE;
  bool tiene_zapatillas = false;
  int giro45Izq = 0;
  int lastF = -1;
  int lastC = -1;
  int contadorAtasco = 0;
  int turnSrRacha = 0;
  int faltaAndar = 0;
  bool sePuedeChocar = false;

  vector<vector<int>> casillasVisitadas;
  bool visitado_inicializado = false;

  int esperando_rescatador = 0;

  list<Action> plan;
  bool hayPlan = false;

  bool recargando = false;
