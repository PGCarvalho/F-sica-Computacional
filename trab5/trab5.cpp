#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS 
#define LLDOUBLE long double
#else
#define LLDOUBLE long long double
#endif

//#include "latticeview.h"
#include <stdlib.h>

#include <iostream>
#include <iomanip>
#include <string>
#include <map>
#include <random>
#include <cmath>
// #include <vector>
#include <algorithm>

#include <stdio.h>
#include <string.h>
#include <fstream>

#include<iostream>
#include "sparselib/sparselib.hh"

using namespace ::std;
using namespace ::sparselib_load;
using ::sparselib::index_type;
using ::sparselib_fun::maxval;
using ::sparselib_fun::minval;
using ::sparselib_fun::absval;

using namespace std;

int seed = 7979;

std::mt19937 gen(seed);
std::uniform_real_distribution<> dis(0.0, 1.0);

//######################################################
//                      MAIN             
//######################################################

int main()
{
	int N = 100;                 // num de intervalos 
	LLDOUBLE L = 10;             // comprimento da barra 
	LLDOUBLE delta = L / N;         // comprimento dos intervalos 
	//delta = L / (N + 1);        
	
	LLDOUBLE valor_1 = (delta / 6.0) - (1.0 / delta);      // para i = j +- 1     e para b[0]
	LLDOUBLE valor_2 = (2.0 / delta) + (2.0 * delta / 3.0);          // para i = j    

	// CCoorMatrix<LLDOUBLE> A = matriz_inicial_5(N, valor_1, valor_2);

	CCoorMatrix<LLDOUBLE> A(N - 1, N - 1, ((N - 1) * 3 - 2));  //inicia matriz N - 1*N - 1, com   nnulos   casas não nulas 

	for (int i = 0; i < N - 1; i++) { A.insert(i, i) = valor_2; }  //em todas as linha se  r == c  tem essa casa tem um 2

	// primeira e ultima linhas são diferentes
	A.insert(0, 1) = valor_1;              // primeira linha, segunda casa = -1
	A.insert(N - 2, N - 3) = valor_1;      // ult linha, penult casa       = -1

	for (int i = 1; i < N - 2; i++) {
		A.insert(i, i - 1) = valor_1;
		A.insert(i, i + 1) = valor_1;
	}

	Vector<LLDOUBLE> b, x;

	b.new_dim(N - 1);
	b = 0;
	b[0] = valor_1;

	x.new_dim(N - 1);
	x = 0;          //não sei se é preciso
	//x = sol_sistema( N, A, b, x);

	//cout << " x inicial " << x << "\n";
	//cout << " b inicial " << b << "\n";

	IdPreco<int> P;                // preconditioner, used for solver ?????? 
	P.build(A);                    // used for solver
	int iter, max_iter = 100;      // number of iterations for iterative solver    // mexer com estes 2   até  as curvas serem iguais para 
	LLDOUBLE epsi = 0.00001;        // tolerance                                    // mexer com estes 2

	LLDOUBLE res = bicgstab(A, b, x, P, epsi, max_iter, iter); //solver	IdPreco<int> P;                // preconditioner, used for solver ?????? 

	//cout << " solution for x " << x << "\n";

	//cout << " A = " << A << "\n";

	for (int i = 0; i < N - 2; i++) {
		cout << x[i] << "\n";
	}
		
	return 0;
}

