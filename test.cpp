#include "Matrix.h"

using namespace std;

int main() {
	try {
		Matrix m1{};
		Matrix m2{};
		cin >> m1;
		cin >> m2;
		cout << "\n";
		cout << m1.solve();
		cout << "\n";
		cout << m1.solve(m2);
		std::vector<std::vector<double>> data{ m1 };
		//cout << m2.solve();
	}
	catch (const std::exception&) {
		std::cerr << "Error";
	}
	return 0;
}

/*
3 5
1 1 2 1 2
1 2 3 4 5
2 3 5 5 7

3 1
7 15 22
*/

/*
4 4
3 5 6 -4
1 2 4 -3
4 5 -2 3
3 8 24 -19
*/