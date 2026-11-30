#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace std;

typedef pair<int, int> arista;

struct Coloreado {
	int k;
	vector<pair<arista, int>> c;
	
	Coloreado () : k(0) {}
	
	bool operator < (const Coloreado &ot) const  {
		return c < ot.c;
	}
};

bool son_vecinos (const arista &a1, const arista &a2) {
	if (a1.second < a2.first)
		return true;
	if (a2.second < a1.first)
		return true;
	if (a1.first < a2.first && a2.second < a1.second)
		return true;
	if (a2.first < a1.first && a1.second < a2.second)
		return true;
	return false;
}

const int MAX_COLORES = 1e6;
long long num_corrida, usado[MAX_COLORES];

Coloreado colorear (const vector<arista> &orden) {
	Coloreado coloreado;
	
	for (const auto &a1 : orden) {
		num_corrida++;
		
		for (const auto &[a2, c] : coloreado.c)
			if (son_vecinos(a1, a2))
				usado[c] = num_corrida;
		
		int color = 0;
		while (usado[color] == num_corrida)
			color++;
		
		coloreado.c.emplace_back(a1, color);
		coloreado.k = max(coloreado.k, color + 1);
	}
	
	sort(coloreado.c.begin(), coloreado.c.end());
	
	return coloreado;
}

int main (int argc, char *argv[]) {
	if (argc != 2) {
		cerr << "Uso: " << argv[0] << " n (1 <= n <= 1414)" << endl;
		return 1;
	}
	int n;
	try {
		size_t pos;
		n = stoi(argv[1], &pos);
		if (argv[1][pos] != '\0' || n < 1 || n > 1414)
			throw invalid_argument("n");
	} catch (const exception &) {
		cerr << "n debe ser un entero entre 1 y 1414." << endl;
		return 1;
	}
	
	set<Coloreado> max_grundy;
	
	vector<arista> orden;
	for (int u = 0; u < n; u++)
		for (int v = u + 1; v < n; v++)
			orden.emplace_back(u, v);
	
	do {
		auto coloreado = colorear(orden);
		
		if (max_grundy.empty() || max_grundy.begin()->k < coloreado.k)
			max_grundy = {coloreado};
		else if (!max_grundy.empty() && max_grundy.begin()->k == coloreado.k)
			max_grundy.insert(coloreado);
	} while (next_permutation(orden.begin(), orden.end()));
	
	cout << n << endl;
	cout << max_grundy.begin()->k << endl;
	cout << max_grundy.size() << endl;
	
	for (const auto &coloreado : max_grundy)
		for (const auto &[arista, color] : coloreado.c)
			cout << arista.first << " " << arista.second << " " << color << endl;
	
	return 0;
}
