// Selected coursework excerpts from Adventurers.
// The UGR supplied the Belkan framework and instructional examples.
// These excerpts depend on the framework and omitted teaching-derived code.

// Energy cost model (original lines 456-539).
int calculoCosteR(const EstadoR &origen, const EstadoR &destino,
                        const vector<vector<unsigned char>> &terreno,
                        const vector<vector<unsigned char>> &altura,
                        Action accion)
{
    char tipo_casilla = terreno[origen.f][origen.c];
    int altura_actual = altura[origen.f][origen.c];
    int altura_destino = altura[destino.f][destino.c];
    int coste = 1;
    int diferencia = 0;

    switch (accion) {
        case WALK:
            if (tipo_casilla == 'A'){
				coste = 100;
				diferencia = 10;
			}
            else if (tipo_casilla == 'T'){
				coste = 20;
				diferencia = 5;
			}
            else if (tipo_casilla == 'S'){
				coste = 2;
				diferencia = 1;
			}
            else{
				coste = 1;
				diferencia = 0;}
            break;
        case RUN:
			if (tipo_casilla == 'A') {
				coste = 150;
				diferencia = 15;
			} else if (tipo_casilla == 'T') {
				coste = 35;
				diferencia = 5;
			} else if (tipo_casilla == 'S') {
				coste = 3;
				diferencia = 2;
			} else {
				coste = 1;
				diferencia = 0;
			}
			break;
        case TURN_L:
			if (tipo_casilla == 'A'){
				return 30;
			}
			else if (tipo_casilla == 'T'){
				return 5;
			}
			else if (tipo_casilla == 'S'){
				return 1;
			}
			else{
				return 1;
			}
        case TURN_SR:
			if (tipo_casilla == 'A'){
				return 16;
			}
			else if (tipo_casilla == 'T'){
				return 3;
			}
			else if (tipo_casilla == 'S'){
				return 1;
			}
			else{
				return 1;
			}

        default:
            return 1;
    }

    if (accion == WALK || accion == RUN) {
        if (altura_destino > altura_actual)
			coste += diferencia;
        else if (altura_destino < altura_actual)
			coste -= diferencia;
    }

    return coste;
}

// Dijkstra search (original lines 541-618).
list<Action> ComportamientoRescatador::Dijkstra(const EstadoR &inicio, const EstadoR &final,
    const vector<vector<unsigned char>> &terreno,
    const vector<vector<unsigned char>> &altura)
{
    int iteraciones = 0;
    int cerrados = 0;

    NodoR current_node;

    priority_queue<NodoR, vector<NodoR>, ComparadorCoste> frontier;

    set<EstadoR, ComparadorEstado> explored;

    map<EstadoR, int, ComparadorEstado> mejorCoste;

    list<Action> path;

    current_node.estado = inicio;
    current_node.coste = 0;

    frontier.push(current_node);
    mejorCoste[inicio] = 0;

    while (!frontier.empty()) {
        iteraciones++;

        NodoR actual = frontier.top();
        frontier.pop();

        if (explored.count(actual.estado)) {

        } else {

            explored.insert(actual.estado);
            cerrados++;

            // Preserve the original shoe pickup when expanding a state.
            if (terreno[actual.estado.f][actual.estado.c] == 'D') {
                actual.estado.zapatillas = true;
            }

            if (actual.estado.f == final.f && actual.estado.c == final.c) {
                path = actual.secuencia;
                break;
            }

            vector<Action> acciones = {WALK, RUN, TURN_SR, TURN_L};
            for (Action accion : acciones) {
                EstadoR next = applyR(accion, actual.estado, terreno, altura);
                next.zapatillas = actual.estado.zapatillas;

                if (next.f >= 0 && next.f < terreno.size() &&
                    next.c >= 0 && next.c < terreno[0].size()) {

                    int nuevo_coste = actual.coste + calculoCosteR(actual.estado, next, terreno, altura, accion);

                    if (mejorCoste.find(next) == mejorCoste.end() || nuevo_coste < mejorCoste[next]) {
                        mejorCoste[next] = nuevo_coste;

                        NodoR hijo = actual;
                        hijo.estado = next;
                        hijo.coste = nuevo_coste;

                        hijo.secuencia.push_back(accion);

                        frontier.push(hijo);
                    }
                }
            }
        }
    }

    std::cout << "Iteraciones: " << iteraciones << std::endl;
    std::cout << "Abiertos (quedan): " << frontier.size() << std::endl;
    std::cout << "Cerrados: " << cerrados << std::endl;

    return path;
}

// Level 1 exploration and visit-count strategy (original lines 926-985).
	// Count observations of nearby cells to prefer less explored areas.
	if (!visitado_inicializado) {
		int nf = mapaResultado.size();
		int nc = mapaResultado[0].size();
		casillasVisitadas = vector<vector<int>>(nf, vector<int>(nc, 0));
		visitado_inicializado = true;
	}

	for (int i = 0; i <= 3; ++i) {
		int df = 0, dc = 0;
		rotarCoordenadasR(df, dc, sensores.rumbo, i);
		int fila = sensores.posF + df;
		int col  = sensores.posC + dc;

		if (fila >= 0 && fila < casillasVisitadas.size() &&
			col  >= 0 && col  < casillasVisitadas[0].size() && !recargando) {
			casillasVisitadas[fila][col]++;
		}
	}

	if (casillasVisitadas[sensores.posF][sensores.posC] >= 30) {
		casillasVisitadas[sensores.posF][sensores.posC] -= 4;

		int r = rand() % 3;
		switch (r) {
			case 0: return TURN_L;
			case 1: return TURN_SR;
			case 2:
				giro45Izq= TURN_SR;
				return TURN_SR;
		}
	}

	int mejor_i = -1;
	bool caminoLejano = false;
	int min_visitas=1000;

	for (int i = 1; i <= 15; ++i) {
		if ((sensores.superficie[i] == 'C' || sensores.superficie[i] == 'S'|| sensores.superficie[i]== 'D') && ViablePorAlturaR(sensores.superficie[i],sensores.cota[i]-sensores.cota[0],tiene_zapatillas)!='P') {
			if(!tiene_zapatillas && sensores.superficie[i] == 'D'){
				mejor_i = i;
				caminoLejano = true;
				break;
			}
			else{
				int f = 0, c = 0;
				rotarCoordenadasR(f, c, sensores.rumbo, i);
				int fRelativa = sensores.posF + f;
				int cRelativa = sensores.posC + c;

				if (fRelativa >= 0 && fRelativa < casillasVisitadas.size() && cRelativa >= 0 && cRelativa < casillasVisitadas[0].size()) {
				if (casillasVisitadas[fRelativa][cRelativa] < min_visitas || (casillasVisitadas[fRelativa][cRelativa] <= min_visitas && sensores.superficie[2] == 'C')) {
					mejor_i = i;
					caminoLejano = true;
					min_visitas = casillasVisitadas[fRelativa][cRelativa];
				}
				}
			}
		}
	}
