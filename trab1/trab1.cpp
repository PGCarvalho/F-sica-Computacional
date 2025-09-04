#include<iostream>
#include<fstream>

#include <cmath> 

#include <stdlib.h> //para a lista?

#include <iomanip>
#include <string>
#include <map>
#include <random>
#include <cmath>

using namespace std;

// outro geardor de numeros aleatorio pq drand48 foi descontinuado
int seed = 7979;

std::mt19937 gen(seed);
std::uniform_real_distribution<> dis(0.0, 1.0);


int seed1 = 10;

int x(long long int n, long long int c, long long int p)
{
	if (n == 0)
	{
		return seed1;
	}
	return ((c * x(n - 1, c, p)) % (p));
}

const int num_int = 5;
int list_n[num_int];

int distribuicao(int n, int c, int p)
{
	for (int i = 0; i < num_int; i++) list_n[i] = 0;  // limpar a lista 

	double val;
	// double limit;
	double ampl = 1.0 / num_int;

	for (int i = 0; i <= n; i++)
	{
		val = ((double)(x(i, c, p)) / (double)(p));

		list_n[int(val / ampl)]++;

	}

	return 0;

	// for(int i= 0; i<num_int; i++) cout << list_n[i] << "\n";  // imprime a lista na consola para testar
	// cout << list_n << "\n";
	// cout  << "ampl = " <<ampl << "\n";
	// (x(i, multi, nmax))
}


int qi2(int n_pontos)  //teste 
{
	//eu aqui devia contar o numero de pontos na lista em vez de passar uma variavel, 
	//ja que fui cao e fiz a variavel global, ao menos nao tem problema de erros, tb sao pocos intervalos 

	//tambem devia chamar a fc distribuiçao de aqui de dentro, pq so eh suposto ser usada sempre que esta eh usada 

	long double sum = 0.0;
	double prob = 1/ num_int;                     //num_int é definio globalmente anteriormente 
	double n_ideal = n_pontos / num_int;          //isto é o numero de pontos por intervalo ideal, = prob * n_pontos 


	for (int j = 0; j < num_int; j++)
	{
		sum += pow((list_n[j] - n_ideal), 2);
	}

	cout << "val qi2 = " << sum / n_ideal << "\n";

	return sum;
}
 

int main()
{
	long long int multi = 3; //este é o "c" no caderno e na fc a cima

	long long int nmax = 31; // "p" 

	long long int range = 20; // número de pontos


	// 1.1 - PONTO 1 

	ofstream afile;
	afile.open("11ponto1.dat", ios::out | ios::trunc);

	for (int i = 0; i < range; i++)
	{
		afile << (double)(x(i, multi, nmax)) / (double)(nmax) << "\t" << (double)(x(i + 1, multi, nmax)) / (double)(nmax) << "\n";
	}


	// 1.1 - PONTO 2

	ofstream bfile;
	bfile.open("11ponto2.dat", ios::out | ios::trunc);

	for (int i = 0; i < range; i++)
	{
		bfile << (double)(x(i, multi, nmax)) / (double)(nmax) << "\t" << (double)(x(i + 1, multi, nmax)) / (double)(nmax) << "\t" << (double)(x(i + 2, multi, nmax)) / (double)(nmax) << "\n";
		//	cfile << (double)(x(i, multi, nmax))/(double)(nmax) << "\t" << (double)(x(i+1, multi, nmax))/(double)(nmax) << "\t" << (double)(x(i+2, multi, nmax))/(double)(nmax) << "\n";
	}


	// 1.1 - PONTO 3

	multi = 16807;
	nmax = 2147482697;
	range = 1000;

	ofstream cfile;
	cfile.open("11ponto3.dat", ios::out | ios::trunc);

	for (int i = 0; i < range; i++)
	{
		cfile << (long double)(x(i, multi, nmax)) / (long double)(nmax) << "\t" << (long double)(x(i + 1, multi, nmax)) / (long double)(nmax) << "\t" << (long double)(x(i + 2, multi, nmax)) / (long double)(nmax) << "\n";
	}

	// FALTA COMPARAR COM O RAND() E DRAND()
	// nao consigo usar drand() porque foi descontinuada
	// uso outro gerador: dis(gen)

	ofstream dfile;
	dfile.open("11ponto31.dat", ios::out | ios::trunc);

	for (int i = 0; i < range; i++)
	{
		dfile << (double)(dis(gen)) << "\t" << (double)(dis(gen)) << "\t" << (double)(dis(gen)) << "\n";
	}

	//######################################################################

	//1.2

	double pi = 3.14159265358979323846;
	long double r;
	long double teta;

	multi = 16807;
	nmax = 2147482697;
	range = 1000;

	ofstream efile;
	efile.open("12.dat", ios::out | ios::trunc);

	for (int i = 0; i <= range; i++)
	{
		r = sqrt((long double)(x(i, multi, nmax)) / (long double)(nmax));
		teta = ((long double)(x(i + 1, multi, nmax)) / (long double)(nmax)) * 2 * pi;

		// cout << i << "\t" << "r = " << r << "\n";

		// r = sqrt(dis(gen));  
		// teta = (dis(gen)) * 2 * pi;

		efile << r * cos(teta) << "\t" << r * sin(teta) << "\n";
	}


	//######################################################################

	//1.3

	double val_qi2;

	// valores baixos 3 31 

	multi = 3;
	nmax = 31;
	range = 30;

	distribuicao(range, multi, nmax);

	val_qi2 = qi2(range);


	// valores da aula

	multi = 16807;
	nmax = 2147482697;
	range = 1000;

	distribuicao(range, multi, nmax);

	val_qi2 = qi2(range);

	return 0;
}

