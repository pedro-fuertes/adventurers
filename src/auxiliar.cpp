// Selected coursework excerpts from Adventurers.
// The UGR supplied the Belkan framework and instructional examples.
// These excerpts depend on the framework and omitted teaching-derived code.

// Energy cost model (original lines 359-415).
int calculoCosteA(const EstadoA &origen, const EstadoA &destino,
	const vector<vector<unsigned char>> &terreno,
	const vector<vector<unsigned char>> &altura,
	Action accion)
{
	char tipoCasilla = terreno[origen.f][origen.c];
    int coste = 1;
    int diferenciaAltura = 0;

	switch(accion){
		case WALK:
			if(tipoCasilla=='A'){
				coste = 100;
				diferenciaAltura = 10;
			}
			else if(tipoCasilla=='T'){
				coste = 20;
				diferenciaAltura = 5;
			}
			else if(tipoCasilla=='S'){
				coste = 2;
				diferenciaAltura = 1;
			}
			else{
				coste = 1;
				diferenciaAltura = 0;
			}
			break;
		case TURN_SR:
			if(tipoCasilla=='A'){
				return 16;
			}
			else if(tipoCasilla=='T'){
				return 3;
			}
			else if(tipoCasilla=='S'){
				return 1;
			}
			else{
				return 1;
			}
			break;
	}

	int altura_actual = altura[origen.f][origen.c];
    int altura_destino = altura[destino.f][destino.c];
	if(accion == WALK){
		if (altura_destino > altura_actual)
			coste += diferenciaAltura;
        else if (altura_destino < altura_actual)
			coste -= diferenciaAltura;

        coste = max(1, coste);
	}

	return coste;
}

// A* search (original lines 417-509).
list<Action> AlgoritmoAestrella(const EstadoA &inicio, const EstadoA &final,
	const vector<vector<unsigned char>> &terreno,
	const vector<vector<unsigned char>> &altura)
{

	priority_queue<NodoAEstrella, vector<NodoAEstrella>, greater<NodoAEstrella>> frontier;

	map<EstadoA, int> costeMinimo;

	int iteraciones = 0;
	int abiertos = 0;
	int cerrados = 0;

	NodoAEstrella nodo_inicial;
	nodo_inicial.estado = inicio;
	nodo_inicial.plan = {};
	nodo_inicial.g = 0;
	nodo_inicial.f = abs(inicio.f - final.f) + abs(inicio.c - final.c);

	frontier.push(nodo_inicial);
	costeMinimo[inicio] = 0;
	abiertos++;

	while (!frontier.empty()) {
        iteraciones++;

        NodoAEstrella actual = frontier.top();
        frontier.pop();

        if (costeMinimo.count(actual.estado) && actual.g > costeMinimo[actual.estado]) {

        } else {

            cerrados++;

            if (actual.estado.f == final.f && actual.estado.c == final.c) {
                std::cout << "Iteraciones: " << iteraciones << std::endl;
                std::cout << "Abiertos: " << abiertos << std::endl;
                std::cout << "Cerrados: " << cerrados << std::endl;
                return actual.plan;
            }

            if (CasillaAccesibleAuxiliar(actual.estado, terreno, altura)) {
                EstadoA siguiente = NextCasillaAuxiliar(actual.estado);

                NodoAEstrella hijo;
                hijo.estado = siguiente;
                hijo.plan = actual.plan;
                hijo.plan.push_back(WALK);

                hijo.g = actual.g + calculoCosteA(actual.estado, siguiente, terreno, altura, WALK);
                hijo.f = hijo.g + abs(siguiente.f - final.f) + abs(siguiente.c - final.c);

                hijo.estado.zapatillas = actual.estado.zapatillas;

                if (terreno[siguiente.f][siguiente.c] == 'D') {
                    hijo.estado.zapatillas = true;
                }

                if (!costeMinimo.count(hijo.estado) || hijo.g < costeMinimo[hijo.estado]) {
                    costeMinimo[hijo.estado] = hijo.g;
                    frontier.push(hijo);
                    abiertos++;
                }
            }

            EstadoA siguiente_giro = actual.estado;
            siguiente_giro.brujula = (siguiente_giro.brujula + 1) % 8;

            NodoAEstrella hijo_giro;
            hijo_giro.estado = siguiente_giro;
            hijo_giro.plan = actual.plan;
            hijo_giro.plan.push_back(TURN_SR);

            hijo_giro.g = actual.g + calculoCosteA(actual.estado, siguiente_giro, terreno, altura, TURN_SR);
            hijo_giro.f = hijo_giro.g + abs(siguiente_giro.f - final.f) + abs(siguiente_giro.c - final.c);

            hijo_giro.estado.zapatillas = actual.estado.zapatillas;

            if (!costeMinimo.count(hijo_giro.estado) || hijo_giro.g < costeMinimo[hijo_giro.estado]) {
                costeMinimo[hijo_giro.estado] = hijo_giro.g;
                frontier.push(hijo_giro);
                abiertos++;
            }
        }
    }

    std::cout << "Iteraciones: " << iteraciones << std::endl;
    std::cout << "Abiertos: " << abiertos << std::endl;
    std::cout << "Cerrados: " << cerrados << std::endl;

    return {};
}

// Level 1 exploration and visit-count strategy (original lines 863-924).
	// Count observations of nearby cells to prefer less explored areas.
	if (!visitado_inicializado) {
		int nf = mapaResultado.size();
		int nc = mapaResultado[0].size();
		casillasVisitadas = vector<vector<int>>(nf, vector<int>(nc, 0));
		visitado_inicializado = true;
	}

	for (int i = 0; i <= 3; ++i) {
		int df = 0, dc = 0;
		rotarCoordenadasA(df, dc, sensores.rumbo, i);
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
				case 0:
					giro45Izq=5;
				 	return TURN_SR;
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
        char tipo = sensores.superficie[i];
        int df, dc;
        rotarCoordenadasA(df, dc, sensores.rumbo, i);
        int f = sensores.posF + df;
        int c = sensores.posC + dc;
        int altura_dif = sensores.cota[i] - sensores.cota[0];

        bool transitable = ViablePorAlturaA(tipo, altura_dif) != 'P' &&
                           tipo != 'P' && tipo != 'M' && tipo != 'A' && tipo != 'T' &&
                           (tipo != 'B' || tiene_zapatillas) &&
                           sensores.agentes[i] == '_';

        if (transitable && f >= 0 && f < casillasVisitadas.size() && c >= 0 && c < casillasVisitadas[0].size()) {
            int visitas = casillasVisitadas[f][c];

            if (visitas < min_visitas || (visitas <= min_visitas && tipo == 'C') ) {
                mejor_i = i;
                min_visitas = visitas;
                caminoLejano = true;
            }
        }
    }

// Level 2 assistant coordination (original lines 1266-1293).
Action ComportamientoAuxiliar::ComportamientoAuxiliarNivel_2(Sensores sensores)
{
	Action accion=IDLE;

	if (giro45Izq > 0) {
        giro45Izq--;
        last_action = (accion = TURN_SR);
        return accion;
	}
	else if(faltaAndar!=0){
		if(sensores.superficie[2]!='P'&& sensores.superficie[2]!='M' && sensores.superficie[2]!='B'&& ViablePorAlturaA(sensores.superficie[2],sensores.cota[2]-sensores.cota[0])!='P'){
			faltaAndar=0;
			last_action = WALK;
			return WALK;
		}else{
			faltaAndar=0;
		}
		for(int i=1; i<=15; i++){
			if(sensores.agentes[i]=='r'){
				accion= TURN_SR;
				giro45Izq= 1;
				faltaAndar=5;
			}
		}
		return accion;
	}
	return IDLE;
}
