#include "game_of_life.h"
#include <ctime>

game_of_life::game_of_life() {
	srand(time(0));  
		for (int i = 0; i < REDAKA; i++) {
		for (int j = 0; j < STUPACA; j++) {
			_generacija[i][j] = slucajna_vrijednost();
			_sljedeca_generacija[i][j] = false;  		}
	}
}

bool game_of_life::slucajna_vrijednost() {
	return (rand() % 2) == 1;  }

bool game_of_life::celija_zauzeta(int i, int j) {
		if (i < 0 || i >= REDAKA || j < 0 || j >= STUPACA) {
		return false;
	}

		return _generacija[i][j];
}

int game_of_life::broji_susjedne_zive_celije(int i, int j) {
	int broj_susjeda = 0;

		for (int di = -1; di <= 1; di++) {
		for (int dj = -1; dj <= 1; dj++) {
						if (di == 0 && dj == 0) {
				continue;
			}

						if (celija_zauzeta(i + di, j + dj)) {
				broj_susjeda++;
			}
		}
	}

	return broj_susjeda;
}

void game_of_life::sljedeca_generacija() {
		
	for (int i = 0; i < REDAKA; i++) {
		for (int j = 0; j < STUPACA; j++) {
			int broj_susjeda = broji_susjedne_zive_celije(i, j);
			bool celija_je_ziva = _generacija[i][j];

						if (celija_je_ziva && (broj_susjeda == 2 || broj_susjeda == 3)) {
				_sljedeca_generacija[i][j] = true;
			}
						else if (celija_je_ziva && (broj_susjeda < 2 || broj_susjeda > 3)) {
				_sljedeca_generacija[i][j] = false;
			}
						else if (!celija_je_ziva && broj_susjeda == 3) {
				_sljedeca_generacija[i][j] = true;
			}
						else {
				_sljedeca_generacija[i][j] = false;
			}
		}
	}

			for (int i = 0; i < REDAKA; i++) {
		for (int j = 0; j < STUPACA; j++) {
			_generacija[i][j] = _sljedeca_generacija[i][j];
		}
	}
}

void game_of_life::iscrtaj() {
		for (int i = 0; i < REDAKA; i++) {
		for (int j = 0; j < STUPACA; j++) {
			if (_generacija[i][j]) {
				cout << "*";  			}
			else {
				cout << ".";  			}
		}
		cout << endl;  	}

		cout << endl;
}