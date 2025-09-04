#include "latticeview.h"
#include <stdlib.h>

#include <iomanip>
#include <string>
#include <map>
#include <random>
#include <cmath>
#include <iostream>
#include<fstream>

#define ImageWidth 1000
#define ImageHeight 1000

using namespace std;

int seed = 7979;

std::mt19937 gen(seed);
std::uniform_real_distribution<> dis(0.0, 1.0);

int const VAZIO = 0;
int const ARVORE = 1;
int const PRESTES_A_ARDER = 2;
int const ARDER = 3;
int const ARDIDO = 4;

//isto dá-me constantes para o comprimento da lista e o lado do quadrado, e uma lista com comprimento enorme onde posso escrever
int const L_MAX = 1000;                    // sou mesmo mau a programar sry
int const N_MAX = L_MAX * L_MAX;
int lat[N_MAX];
int distancia[N_MAX];

int L = 15;

int index(int row, int column)
{
	return (row * L) + column;
}

void gerar_agregado(double prob)
{
	for (int r = 0; r < L; r++) {
		for (int c = 0; c < L; c++) {
			int i = index(r, c);
			lat[i] = (dis(gen) > prob) ? VAZIO : ARVORE;        //coloca arvore com prob prob      //primeiro é o false. pq false é 0?
			distancia[i] = 0;                                   //cria lista distancia a 00s 
		}
	}
}

//condicoes de fronteira de torus, feito para toda a coordenada pq seria simples de implementar 
//int cdfront(int r, int c)               
//{
//	if (r < 0) { return index(L, c); }
//	if (r > L) { return index(0, c); }
//
//	if (c < 0) { return index(L, c); }
//	if (c > 0) { return index(0, c); }
//
//	return index(r, c);
//}

////condicoes de fronteira, altera a coordenada para tratar configuracao como um torus          //a usar para 
//int cdf(int coordenada)
//{
//	if (coordenada < 0) { return coordenada + L; }
//	if (coordenada > L) { return coordenada - L; }
//
//	return coordenada;
//}

int min_dist;
int max_time = 0;

bool queima_v2()
{
	int n_passo = 1;

	int r = 0;
	int c = 0;

	//se ARVORE na primeira linha passa a ARDER      //a configuraçao foi gerada anteriormente á fc 
	for (c = 0; c < L; c++) {
		int i = index(r, c);
		if (lat[i] == ARVORE) {
			lat[i] = ARDER;
			distancia[i] = n_passo;
		}
	}

	//repetir enquanto houver ARDER  

	bool arde = true;
	int count_ARDER = 0;
	int i;

	//para cada casa 
	for (r = 0; r < L; r++) {
		for (c = 0; c < L; c++) {
			i = index(r, c);
			if (lat[i] == ARDER) count_ARDER++;
		}
	}
	if (count_ARDER == 0) arde = false;

	while (arde)
	{
		n_passo++;

		//vizinho de ARDER passa a PRESTES_A_ARDER
		//para cada casa se ARVORE 	  
		for (r = 0; r < L; r++) {
			for (c = 0; c < L; c++) {
				i = index(r, c);
				if (lat[i] == ARVORE)
				{
				//	//se casa a esq ARDER, passa a PRESTES_A_ARDER
				//	if (lat[index(r, cdf(c - 1))] == ARDER)
				//	{
				//		lat[i] = PRESTES_A_ARDER;
				//		if (distancia[i] == 0) distancia[i] = n_passo;
				//	}

				//	//se casa a dir ARDER, passa a PRESTES_A_ARDER
				//	if (lat[index(r, cdf(c + 1))] == ARDER)
				//	{
				//		lat[i] = PRESTES_A_ARDER;
				//		if (distancia[i] == 0) distancia[i] = n_passo;
				//	}

				//	//se casa a baixo ARDER, passa a PRESTES_A_ARDER
				//	if (lat[index(cdf(r - 1), c)] == ARDER)
				//	{
				//		lat[i] = PRESTES_A_ARDER;
				//		if (distancia[i] == 0) distancia[i] = n_passo;
				//	}

				//	//se nao na ultima linha e casa a cima ARDER, passa a PRESTES_A_ARDER    
				//	if (r != L - 1 && lat[index(cdf(r + 1), c)] == ARDER)
				//	{
				//		lat[i] = PRESTES_A_ARDER;
				//		if (distancia[i] == 0) distancia[i] = n_passo;
				//	}

					//se nao na primeira coluna e casa a esq ARDER, passa a PRESTES_A_ARDER
					if (c != 0 && lat[index(r, c - 1)] == ARDER)
					{
						lat[i] = PRESTES_A_ARDER;
						if (distancia[i] == 0) distancia[i] = n_passo;
					}

					//se nao na ultima coluna e casa a dir ARDER, passa a PRESTES_A_ARDER
					else if (c != L - 1 && lat[index(r, c + 1)] == ARDER)
					{
						lat[i] = PRESTES_A_ARDER;
						if (distancia[i] == 0) distancia[i] = n_passo;
					}

					//se nao na primeira linha e casa a baixo ARDER, passa a PRESTES_A_ARDER
					else if (r != 0 && lat[index(r - 1, c)] == ARDER)
					{
						lat[i] = PRESTES_A_ARDER;
						if (distancia[i] == 0) distancia[i] = n_passo;
					}

					//se nao na ultima linha e casa a cima ARDER, passa a PRESTES_A_ARDER    
					else if (r != L - 1 && lat[index(r + 1, c)] == ARDER)
					{
						lat[i] = PRESTES_A_ARDER;
						if (distancia[i] == 0) distancia[i] = n_passo;
					}
				}
			}
		}

		// cout << "passo= " << n_passo << "\n";

	//PRESTES_A_ARDER passa a ARDER, ARDER passa a ARVORE    
		//para cada casa
		for (r = 0; r < L; r++) {
			for (c = 0; c < L; c++) {
				i = index(r, c);
				//se PRESTES_A_ARDER passa a ARDER
				if (lat[i] == PRESTES_A_ARDER) lat[i] = ARDER;

				//se nao e ARDER passa a ARVORE 
				else if (lat[i] == ARDER) lat[i] = ARDIDO;
			}
		}

		////sair do ciclo
		//count_ARDER = 0;
		////para cada casa 
		//for (r = 0; r < L; r++) {
		//	for (c = 0; c < L; c++) {
		//		i = index(r, c);
		//		if (lat[i] == ARDER) count_ARDER++;
		//	}
		//}
		//if (count_ARDER == 0) arde = false;

		//sair do ciclo, sempre exceto se 
		arde = false;
		for (int pos = 0; pos < N_MAX; pos++) {
			if (lat[pos] == ARDER) { 
				arde = true;
				break;
			}
		}
		

	}

	r = L - 1;
	min_dist = L * L;

	// para cada casa na ultima linha se  N
	for (c = 0; c < L; c++) {
		i = index(r, c);
		if (distancia[i] != 0 && distancia[i] < min_dist) min_dist = distancia[i];
	}

	max_time = n_passo - 1;

	if (min_dist != L * L) return true;
	return false;
}

void print_agregado()
{
	for (int k = L - 1; k >= 0; k--)
	{
		for (int q = 0; q < L; q++)
		{
			cout << " |" << lat[L * k + q] << "|";
		}
		cout << "\n";
	}
	cout << "\n\n\n\n";
}

void print_distancia()
{
	for (int k = L - 1; k >= 0; k--)
	{
		for (int q = 0; q < L; q++)
		{
			cout << " |" << distancia[L * k + q] << "|";
		}
		cout << "\n";
	}
	cout << "\n\n\n\n";
}


long double media_min_dist;
long double media_max_time;
int const numero = 1000;

void val_medias(double p)
{
	int N = L * L;

	int count_perc = 0;

	int min_dist_total = 0;
	int max_time_total = 0;

	for (int i = 0; i < numero; i++) {
		gerar_agregado(p);
		if (queima_v2()) count_perc++;
		if (min_dist < N) min_dist_total += min_dist;  //eu podia mudar isto para nao ter de fazer esta conta ao por min dist =0 qd não ha 
		max_time_total += max_time;
	}


	// cout << soma_min_dist << "/" << count_perc << "\n"; 

	media_min_dist = (long double) min_dist_total / (long double) count_perc;
	media_max_time = (long double) max_time_total / (long double) numero;

	cout << "numero de agregados percolativos: " << count_perc << " em " << numero << " agregasdos gerados\n";
	// cout << "media de minima distancia de um lado ao outro (apenas para os que chegam): " << soma_min_dist << "/" << count_perc << " = " << media_min_dist << "\n";
	// cout << "media de tempo maximo: " << soma_max_time << "/" << numero << " = " << media_max_time << "\n";
}

int main()
{
	double prob = 0.5;

	prob = 0.2;
	gerar_agregado(prob);
	Print_lattice(lat, L, L, ImageWidth, ImageHeight, "floresta_02.ppm");

	prob = 0.4;
	gerar_agregado(prob);
	Print_lattice(lat, L, L, ImageWidth, ImageHeight, "floresta_04.ppm");

	prob = 0.6;
	gerar_agregado(prob);
	Print_lattice(lat, L, L, ImageWidth, ImageHeight, "floresta_06.ppm");

	prob = 0.8;
	gerar_agregado(prob);
	Print_lattice(lat, L, L, ImageWidth, ImageHeight, "floresta_08.ppm");



	//######################################################################

	// 2.2

	// esta parte do trabalho nao vou apresentar resultados e vou em vez disso explicar o metodo da queima e como fiz as contagens de min_dist e max_time 

	//######################################################################

	// 2.3

	// ponto 1     p = 0.5; L = 15;  vou omitir?

	// ponto 2  

	//int lista_para_graf[numero];

	ofstream afile;
	afile.open("media_min_dist.dat", ios::out | ios::trunc);

	ofstream bfile;
	bfile.open("media_max_time.dat", ios::out | ios::trunc);

	for (double i = 0; i < 9; i++) {
		prob = i / 20.0;

		val_medias(prob);

		afile << prob << "\t" << media_min_dist << "\n";
		bfile << prob << "\t" << media_max_time << "\n";
	}

	for (double i = 0; i < 20; i++) {
		prob = 0.45 + (i / 20.0) / 10;

		val_medias(prob);

		afile << prob << "\t" << media_min_dist << "\n";
		bfile << prob << "\t" << media_max_time << "\n";
	}

	for (double i = 0; i < 10; i++) {
		prob = 0.55 + i / 20.0;

		val_medias(prob);

		afile << prob << "\t" << media_min_dist << "\n";
		bfile << prob << "\t" << media_max_time << "\n";
	}

	// for (int i=0; i < 20; i++) {
		// prob = i/20.0;

		// val_medias(prob);

		// afile << prob << "\t" << media_min_dist << "\n";
		// bfile << prob << "\t" << media_max_time << "\n";		
	// }



	// ponto 3 

	prob = 0.5;
	char filename[255];

	// int lista_L[10] = {10, 15, 25, 50, 75, 100, 250, 500, 750, 1000};

	for (int j = 10; j < 101; j += 10) {
		L = j;

		ofstream cfile;
		sprintf_s(filename, "media_min_dist_%i.dat", L);
		cfile.open(filename, ios::out | ios::trunc);

		ofstream dfile;
		sprintf_s(filename, "media_max_time_%i.dat", L);
		dfile.open(filename, ios::out | ios::trunc);

		for (int i = 0; i < 9; i++) {
			prob = i / 20.0;

			val_medias(prob);

			cfile << prob << "\t" << media_min_dist << "\n";
			dfile << prob << "\t" << media_max_time << "\n";

			// cfile.flush();
			// dfile.flush();
		}

		for (int i = 0; i < 10; i++) {
			prob = 0.45 + (i / 10.0) / 10;


			val_medias(prob);

			cfile << prob << "\t" << media_min_dist << "\n";
			dfile << prob << "\t" << media_max_time << "\n";

			// cfile.flush();
			// dfile.flush();		
		}

		for (int i = 0; i < 10; i++) {
			prob = 0.55 + i / 20.0;

			val_medias(prob);

			cfile << prob << "\t" << media_min_dist << "\n";
			dfile << prob << "\t" << media_max_time << "\n";

			// cfile.flush();
			// dfile.flush();
		}

		cfile.close();
		dfile.close();
	  }

	//val_medias(prob);

	return 0;
}