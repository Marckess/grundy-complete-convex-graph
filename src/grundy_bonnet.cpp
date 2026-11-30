#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>

using namespace std;

typedef pair<int, int> arista;

const int MAX = 66;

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

int n, m;
arista ind_a_ari[MAX];
long long adj[MAX];

unordered_map<long long, int> mem;
int dp (long long);
void reconstruccion (long long, int);

void clanes_maximales (long long mask, long long c, long long p, long long s) {
	if (!p && !s) {
		mem[mask] = max(mem[mask], dp(mask & ~c) + 1);
		return;
	}
	if (!p)
		return;
	int u = -1, mx = -1;
	long long aux = p | s;
	while (aux) {
		int i = __builtin_ctzll(aux);
		aux &= aux - 1;
		int cnt = __builtin_popcountll(p & adj[i]);
		if (cnt > mx) {
			mx = cnt;
			u = i;
		}
	}
	long long candidatos = p & ~adj[u];
	while (candidatos) {
		int i = __builtin_ctzll(candidatos);
		long long bit = 1ll << i;
		clanes_maximales(mask, c | bit, p & adj[i], s & adj[i]);
		p &= ~bit;
		s |= bit;
		candidatos &= ~bit;
	}
}

int dp (long long mask) {
	if (!mask)
		return 0;
	
	if (mem.count(mask))
		return mem[mask];
	
	clanes_maximales(mask, 0, mask, 0);
	
	return mem[mask];
}

bool clanes_maximales_reconstruccion (long long mask, long long c, long long p, long long s, int color) {
	if (!p && !s) {
		if (dp(mask) == dp(mask & ~c) + 1) {
			for (int i = 0; i < m; i++)
				if (c & (1ll << i))
					cout << ind_a_ari[i].first << " " << ind_a_ari[i].second << " " << color << endl;
			reconstruccion(mask & ~c, color + 1);
			
			return true;
		} else {
			return false;
		}
	}
	
	if (s) {
		long long aux = s;
		for (int i = 0; i < m; i++)
			if (p & (1ll << i))
				aux &= adj[i];
		
		if (aux == s)
			return false;
	}
	
	for (int i = 0; i < m; i++)
		if (p & (1ll << i)) {
			if (clanes_maximales_reconstruccion(mask, c | (1ll << i), p & adj[i], s & adj[i], color))
				return true;
			
			p &= ~(1ll << i);
			s |= 1ll << i;
		}
	
	return false;
}

void reconstruccion (long long mask, int color) {
	clanes_maximales_reconstruccion(mask, 0, mask, 0, color);
}

int main (int argc, char *argv[]) {
	if (argc != 2) {
		cerr << "Uso: " << argv[0] << " n (1 <= n <= 11)" << endl;
		return 1;
	}
	try {
		size_t pos;
		n = stoi(argv[1], &pos);
		if (argv[1][pos] != '\0' || n < 1 || n > 11)
			throw invalid_argument("n");
	} catch (const exception &) {
		cerr << "n debe ser un entero entre 1 y 11." << endl;
		return 1;
	}
	m = n * (n - 1) / 2;
	
	for (int i = 0, ind = 0; i < n; i++)
		for (int j = i + 1; j < n; j++, ind++)
			ind_a_ari[ind] = {i, j};
	
	for (int i = 0; i < m; i++)
		for (int j = 0; j < m; j++)
			if (i != j && !son_vecinos(ind_a_ari[i], ind_a_ari[j]))
				adj[i] |= 1ll << j;
	
	cout << n << endl;
	cout << dp((1ll << m) - 1) << endl;
	cout << 1 << endl;
	
	reconstruccion((1ll << m) - 1, 0);
	
	return 0;
}
