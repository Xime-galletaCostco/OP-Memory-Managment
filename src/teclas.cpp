#include <conio.h>

bool SPresionada() {
	bool presionada = false;
	while (_kbhit()) {
		char c = _getch();
		if (c == 'S' || c == 's') {
			presionada = true;
		}
	}
	return presionada;
}

bool APresionada() {
	bool presionada = false;
	while (_kbhit()) {
		char c = _getch();
		if (c == 'A' || c == 'a') {
			presionada = true;
		}
	}
	return presionada;
}

bool DPresionada() {
	bool presionada = false;
	while (_kbhit()) {
		char c = _getch();
		if (c == 'D' || c == 'd') {
			presionada = true;
		}
	}
	return presionada;
}