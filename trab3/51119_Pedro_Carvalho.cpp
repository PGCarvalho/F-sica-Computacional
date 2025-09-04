#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS 
#define LLDOUBLE long double
#else
#define LLDOUBLE long long double
#endif

#include "latticeview.h"
#include <stdlib.h>

#include <iomanip>
#include <string>
#include <map>
#include <random>
#include <cmath>
#include <vector>
#include <algorithm>

#include <stdio.h>
#include <string.h>


//#define ImageWidth 1000
//#define ImageHeight 1000
//#define MIN(a,b) ((a)>(b) ? (a):(b))
#define COMP_FICH 100
#define DENSIDADE 2.69890

using namespace std;

int seed = 7979;

std::mt19937 gen(seed);
std::uniform_real_distribution<> dis(0.0, 1.0);


//######################################################
//          CONSTANTES  E  VARAVEIS GLOBAIS
//######################################################

const int TOTAL = 0;         //coef de atenuacao total
const int FOTO = 1;          //coef de atenuacao devido ao efeito foto eletrico 
const int RAY = 2;           //coef de atenuacao devido a disp elastic de rayleigh
const int COMP = 3;          //coef de atenuacao devido ao efeito de compton

const LLDOUBLE MEW_F = 3.19 * pow(10, 3);               //val de coef de atenuacao devido ao efeito foto eletrico 
const LLDOUBLE MEW_R = 6.09;                            //val de coef de atenuacao devido a disp elastic de rayleigh
const LLDOUBLE MEW_C = 3.83 * pow(10, -2);              //val de coef de atenuacao devido ao efeito de compton 
const LLDOUBLE MEW_T = MEW_F + MEW_R + MEW_C;           //val de coef de atenuacao total  
const LLDOUBLE SIM_INV_MEW_T = -1.0 / MEW_T;            //simetrico do inverso de MEW_T

//se num aleatorio < val_mew acontece este evento
const LLDOUBLE VAL_MEW_F = MEW_F / MEW_T;
const LLDOUBLE VAL_MEW_R = VAL_MEW_F + MEW_R / MEW_T;
const LLDOUBLE VAL_MEW_C = VAL_MEW_R + MEW_C / MEW_T;  //nao uso mas whatever 


//######################################################
//   COMPRIMENTO QUE ATRAVESSA E EVENTO QUE OCORRE
//######################################################

LLDOUBLE x()  //comprimento 
{
	//cout << "- (1.0 / MEW_T) = " << -(1.0 / MEW_T) << "\n";
	//cout << "log(1.0 - dis(gen)) = " << log(1.0 - dis(gen)) << "\n";
	//cout << "SIM_INV_MEW_T* log(1.0 - dis(gen)) = " << SIM_INV_MEW_T * log(1.0 - dis(gen)) << "\n";

	return SIM_INV_MEW_T * log(1.0 - dis(gen));
}

int evento()
{
	LLDOUBLE valor = dis(gen);

	if (valor < VAL_MEW_F) { return FOTO; }
	if (valor < VAL_MEW_R) { return RAY; }
	return COMP;
}

//######################################################
//   FUNCOES EQUIV AS CONSTANTES E VARAVEIS GLOBAIS
//######################################################

int indice(vector<LLDOUBLE> prob)
{
	int num = dis(gen);
	int index = 0;
	for_each(prob.begin(), prob.end(), [&](LLDOUBLE& d) { if (d > num) { return index; } index++; });
	return COMP_FICH - 1;  //isto eh e******* mas eh preciso para compilar entao para o caso manda o ultimo cena
}

LLDOUBLE sin_inv_mew_T(int ind, vector<LLDOUBLE> lista_T)
{
	return -1.0 / lista_T[ind];
}

//######################################################
//   COMPRIMENTO QUE ATRAVESSA E EVENTO QUE OCORRE 2
//######################################################

LLDOUBLE x2(vector<LLDOUBLE> p, vector<LLDOUBLE> T)  //comprimento 
{
	int index = indice(p);

	return sin_inv_mew_T(index, T) * log(1.0 - dis(gen));
}

//######################################################
//                TRATAR  FICHEIROS  
//######################################################

FILE* abre_ficheiro(char* nome_f)
{
	FILE* f = fopen(nome_f, "a+");
	return f;
}

int fecha_ficheiro(FILE* f)
{
	return fclose(f);
}

vector<LLDOUBLE> converte_vetor(char* nome_ficheiro)
{
	vector<LLDOUBLE> vetor(COMP_FICH);
	FILE* ficheiro = abre_ficheiro(nome_ficheiro);

	//para cada elemento do ficheiro
	for (int i = 0; i < COMP_FICH; i++)
	{
		fscanf(ficheiro, "%Lf;", &vetor[i]);        //devia ter & antes do E[i]?????
		//cout << "vetor[" << i << "]" << vetor[i] << "\n";
	}

	fecha_ficheiro(ficheiro);

	return vetor;
}

//######################################################
//                      MAIN             
//######################################################

int main()
{
	//######################################################################

	//3.1 ponto 1 

	const int n_intervalos = 1000;                          //numero de intervalos
	const int n_fot = 100000;                               //numero de fotoes que serao gerados

	vector<LLDOUBLE> lista_x(n_fot, 0);                     //lista de comprimentos atravesado por cada fotao

	//gerar a lista dos x
	for_each(lista_x.begin(), lista_x.end(), [](LLDOUBLE& d) { d = x(); });

	//organiza
	sort(lista_x.begin(), lista_x.end());

	//devolve o numero de intervalos para reduzir o numero de fotoes para metade 
	cout << "3.1 ponto 1 - comprimento para metade = " << lista_x[(n_fot / 2) - 1] << "\n";

	//######################################################################

	//3.1 ponto 2

	ofstream afile;
	afile.open("31ponto2.dat", ios::out | ios::trunc);

	vector<int> conta_fot(n_intervalos, 0);                          //lista num de fotoes que morrem por intervalo

	LLDOUBLE delta_x = (lista_x[n_fot - 1] - lista_x[0]) / (LLDOUBLE)(n_intervalos - 1);

	//distrbuir for intervalos que contam o num de fotoes sobreviventes por intervalo de comprimento delta_x

	//sort(lista_x.begin(), lista_x.end());     //está aqui só para o caso de ter comentado o ex anterior 

	//para cada fotao na lista, soma ao intervalo onde morre
	for_each(lista_x.begin(), lista_x.end(), [&](LLDOUBLE& d) {
		conta_fot[(int)(d / delta_x)]++;
		});

	int index = 0;
	for_each(conta_fot.begin(), conta_fot.end(), [&](int& i) {
		afile << index++ << "\t" << i << "\n";;
		});

	//######################################################################

	//3.2 - ponto 1

	vector<LLDOUBLE> prob_c = converte_vetor((char*)"probabilidades_cumulativas.txt");
	vector<LLDOUBLE> lista_mew_T = converte_vetor((char*)"lista_mew_T.txt");

	vector<LLDOUBLE> lista_x2(n_fot, 0);                     //lista de comprimentos atravesado por cada fotao

	//gerar a lista dos x
	for_each(lista_x2.begin(), lista_x2.end(), [&](LLDOUBLE& d) { d = x2(prob_c, lista_mew_T); });

	//organiza
	sort(lista_x2.begin(), lista_x2.end());

	//devolve o numero de intervalos para reduzir o numero de fotoes para metade 
	cout << "3.2 ponto 1 - comprimento para metade = " << lista_x2[(n_fot / 2) - 1] << "\n";

	//######################################################################

	//3.2 ponto 2

	ofstream bfile;
	bfile.open("32ponto2.dat", ios::out | ios::trunc);

	vector<int> conta_fot2(n_intervalos, 0);                          //lista num de fotoes que morrem por intervalo

	LLDOUBLE delta_x2 = (lista_x2[n_fot - 1] - lista_x2[0]) / (LLDOUBLE)(n_intervalos - 1);

	//distrbuir for intervalos que contam o num de fotoes sobreviventes por intervalo de comprimento delta_x

	//sort(lista_x2.begin(), lista_x2.end());     //está aqui só para o caso de ter comentado o ex anterior 

	//para cada fotao na lista, soma ao intervalo onde morre
	for_each(lista_x2.begin(), lista_x2.end(), [&](LLDOUBLE& d) {
		conta_fot2[(int)(d / delta_x2)]++;
		});

	int index2 = 0;
	for_each(conta_fot2.begin(), conta_fot2.end(), [&](int& i) {
		bfile << index2++ << "\t" << i << "\n";;
	});


	//######################################################################

	//3.2 ponto 3



	return 0;
}


//  ################## A FAZER #################
//  
//
// 
//

	//vector<LLDOUBLE> E = converte_vetor((char*)"energias.txt");
	//vector<LLDOUBLE> mew_F = converte_vetor((char*)"listaF.txt");
	//vector<LLDOUBLE> mew_C = converte_vetor((char*)"listaC.txt");
	//vector<LLDOUBLE> mew_R = converte_vetor((char*)"listaR.txt");
//ofstream cfile;
//cfile.open("listaT.txt", ios::out | ios::trunc);
//
//for (int i = 0; i < 100; i++) {
//	cfile << mew_F[i] + mew_C[i] + mew_R[i] << "\n";
//}
//cfile.close();
//
//vector<LLDOUBLE> lista_1 = converte_vetor((char*)"listaT.txt");
//
//ofstream dfile;
//dfile.open("lista_mew_T.txt", ios::out | ios::trunc);
//
//for (int i = 0; i < 100; i++) {
//	dfile << lista_1[i] * DENSIDADE << "\n";
//}
//dfile.close();

//vector<LLDOUBLE> lista_2 = converte_vetor((char*)"lista_mew_T.txt");

	//for (int i = 0; i < n_fot; i++)
	//{
	//	lista_x[i] = x();
	//	//cout << i << ".    " << lista_x[i] << "\n";
	//}

	//ofstream bfile;
	//bfile.open("probabilidades_cumulativas.txt", ios::out | ios::trunc);

	//LLDOUBLE a = 0;
	//for (int i = 0; i < 100; i++) {
	//	a += prob[i];
	//	bfile << a << "\n";
	//}

	//LLDOUBLE delta_x = (5.0 / (LLDOUBLE) (n_intervalos)) * pow(10, (int) (log(lista_x[n_fot-1])) );   //isto foi escolhido de modo que maior valor esteja na ultima casa


//for (int i = 0; i < n_fot; i++) {  

	//	//if (lista_x[i] < (double)(i+1)*delta_x) { conta_fot[j]++; }
	//	//else {
	//	//	afile << j << "\t" << conta_fot[j] << "\n";
	//	//	j++;
	//	//}
