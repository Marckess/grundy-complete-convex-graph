#include <algorithm>
#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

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

void dominantes_minimales(long long U, long long S, long long C, vector<long long> &mc) {
	if (!U) {
		mc.push_back(C);
		return;
	}

	long long in[MAX] = {}, R[MAX] = {};

	for (int i = 0; i < m; i++) {
		if ((S >> i) & 1) {
			R[i] = adj[i] & U;
			if (!R[i]) {
				S &= ~(1LL << i);
				R[i] = 0;
				continue;
			}

			for (int u = 0; u < m; u++)
				if ((R[i] >> u) & 1)
					in[u] |= (1LL << i);
		} else {
			R[i] = 0;
		}
	}

	if (!S)
		return;
	for (int u = 0; u < m; u++)
		if (((U >> u) & 1) && !in[u])
			return;

	for (int u = 0; u < m; u++) {
		if (((U >> u) & 1) && __builtin_popcountll(in[u]) == 1) {
			long long only = in[u];
			int i = __builtin_ctzll(only);
			dominantes_minimales(U & ~R[i], S & ~only, C | only, mc);
			return;
		}
	}

	for (int u = 0; u < m; u++) if ((U >> u) & 1) {
		for (int v = 0; v < u; v++) if ((U >> v) & 1) {
			if (in[u] == in[v]) {
				dominantes_minimales(U & ~(1LL << u), S, C, mc);
				return;
			}
		}
	}

	for (int u = 0; u < m; u++) if ((U >> u) & 1) {
		if (!in[u]) continue;

		bool ok = true;
		for (int i = 0; i < m; i++) if ((in[u] >> i) & 1) {
			if (__builtin_popcountll(R[i]) != 1) {
				ok = false;
				break;
			}
		}

		if (!ok) continue;

		long long S0 = in[u];
		for (int i = 0; i < m; i++) if ((S0 >> i) & 1)
			dominantes_minimales(U & ~(1LL << u), S & ~S0, C | (1LL << i), mc);
		return;
	}

	int sz = 0;
	vector<int> Smax;
	for (int i = 0; i < m; i++)
		if ((S >> i) & 1LL)
			sz = max(sz, (int)__builtin_popcountll(R[i]));

	for (int i = 0; i < m; i++)
		if (((S >> i) & 1) && __builtin_popcountll(R[i]) == sz)
			Smax.push_back(i);

	vector<int> f2;
	for (int u = 0; u < m; u++)
		if (((U >> u) & 1) && __builtin_popcountll(in[u]) == 2)
			f2.push_back(u);

	for (int i : Smax) {
		bool has_f2 = false;
		for (int u : f2)
			if ((R[i] >> u) & 1) {
				has_f2 = true;
				break;
			}

		if (!has_f2) continue;

		dominantes_minimales(U & ~R[i], S & ~(1LL << i), C | (1LL << i), mc);

		long long S0 = 0;
		for (int u : f2) {
			if ((R[i] >> u) & 1) {
				S0 |= (in[u] & ~(1LL << i));
			}
		}

		long long NU = U;
		for (int j = 0; j < m; j++)
			if ((S0 >> j) & 1)
				NU &= ~R[j];

		dominantes_minimales(NU, S & ~(S0 | (1LL << i)), C | S0, mc);
		return;
	}

	for (int i : Smax) {
		if (__builtin_popcountll(R[i]) >= 3) {
			dominantes_minimales(U & ~R[i], S & ~(1LL << i), C | (1LL << i), mc);
			dominantes_minimales(U, S & ~(1LL << i), C, mc);
			return;
		}
	}

	for (int i : Smax) {
		int sub = -1;
		for (int j = 0; j < m; j++) {
			if (j == i) continue;
			if (!((S >> j) & 1)) continue;
			if ((R[i] & R[j]) == R[j]) {
				sub = j;
				break;
			}
		}

		if (sub != -1) {
			dominantes_minimales(U & ~R[i], S & ~((1LL << i) | (1LL << sub)), C | (1LL << i), mc);
			dominantes_minimales(U, S & ~(1LL << i), C, mc);
			return;
		}
	}

	int u = -1, mx = -1;
	for (int x = 0; x < m; x++) if ((U >> x) & 1) {
		int f = __builtin_popcountll(in[x]);
		if (f > mx) {
			mx = f;
			u = x;
		}
	}

	for (int i = 0; i < m; i++) if ((in[u] >> i) & 1) {
		for (int v = 0; v < m; v++) {
			if (v == u) continue;
			if (!((R[i] >> v) & 1)) continue;

			long long Su = 0, Sv = 0;
			for (int j = 0; j < m; j++) {
				if ((S >> j) & 1) {
					if ((R[j] >> u) & 1) Su |= (1LL << j);
					if ((R[j] >> v) & 1) Sv |= (1LL << j);
				}
			}

			dominantes_minimales(U & ~R[i], S & ~Su, C | (1LL << i), mc);
			dominantes_minimales(U & ~R[i], S & ~Sv, C | (1LL << i), mc);
			dominantes_minimales(U, S & ~(1LL << i), C, mc);
			return;
		}
	}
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
			if (i == j || son_vecinos(ind_a_ari[i], ind_a_ari[j]))
				adj[i] |= 1ll << j;
	
	unordered_map<long long, int> mem[MAX];
	unordered_map<long long, long long> from[MAX];
	
	mem[m][(1ll << m) - 1] = 0, from[m][(1ll << m) - 1] = -1;
	
	for (int i = m; i > 0; i--) {
		for (const auto [mask, mx] : mem[i]) {
			vector<long long> mc;
			dominantes_minimales(mask, mask, 0, mc);
			
			for (auto c : mc) {
				long long to = mask & ~c;
				int sz = __builtin_popcountll(to);
				
				if (mem[sz][to] < mx + 1) {
					mem[sz][to] = mx + 1;
					from[sz][to] = c;
				}
			}
		}
	}
	
	cout << n << endl;
	cout << mem[0][0] << endl;
	cout << 1LL << endl;
	
	long long u = 0;
	int c = mem[0][0] - 1;
	
	while (from[__builtin_popcountll(u)][u] != -1) {
		long long clase = from[__builtin_popcountll(u)][u];
		for (int i = 0; i < m; i++)
			if ((clase >> i) & 1LL)
				cout << ind_a_ari[i].first << " " << ind_a_ari[i].second << " " << c << endl;
		u |= clase;
		c--;
	}
	
	return 0;
}
