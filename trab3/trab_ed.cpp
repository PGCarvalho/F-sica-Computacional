#include <iostream>
#include <math.h>
#include <vector>
#include <fstream>
#include <string>
#include <stdlib.h>
#include <algorithm>
using namespace std;

//variáveis globais
double mut = 3196.1283;
long double muf = 3.19*pow(10,3);
double mur = 6.09;
long double muc = 3.83*pow(10,-2);
long double pf = muf/mut;
long double pr = mur/mut;
long double pc = muc/mut;	
//

double geraX()
{
	long double mut = 3196.1283; 
	long double xj = -(1/mut)*log(1-drand48());

	return(xj);
}

double geraP(double x)
{
	long double mut = 3196.1283;
	long double p = exp(-mut * x);
	
	return(p);
}

//Não funciona, n sei pq
//char determinaEvento(long double pc, long double pr, long double pf, long double p)
//{
//	if(p <= pc)
//	{
//		return 'c';
//	
//	} 
//	
//	if (p > pc && p <= (pr+pc)) 
//	{
//		return 'r';
	
//	} 

//	if(p > (pr+pc)){

//		return 'f';
//	}

			
//}

void geraFotoes()
{
	int n = 100000; //número de fotões
	int nBins = 2000; //quantidade de bins do histograma
	double delta = 5 * pow(10,-7); //intervalo de valores de cada bin
	vector<double> guardaX;
	vector<double> guardaP;
	//vector<int> guardaEvento;
	vector<int> bins(nBins, 0);
	vector<int> sobramX(nBins);
	ofstream data_31("data31.txt");
	
	//gerar os fotões
	for(int counter = 0; counter < n; counter++)
	{
		long double xi = geraX();
		guardaX.push_back(xi);
		guardaP.push_back(geraP(xi));
	}

	//distribuir pelos bins
	for(int i = 0; i < n; i++)
	{
		int k = int(guardaX[i]/delta);
		if( k < nBins-1)
		{
			bins[k] +=1;
		} else {
			bins[nBins-1] +=1;
	
		}
	}

	
	//calcular a espessura
	sort(guardaX.begin(), guardaX.end()); 
	cout << guardaX[(n/2)-1] << endl;
	
	sobramX[0] = n - bins[0];
	
	for(int m = 1; m <nBins; m++)
	{
		sobramX[m] = sobramX[m-1] - bins[m];		
	}
	
	
	for (int q = 0; q < nBins-1; q++)
	{
		data_31 << q * delta << "\t" << double(sobramX[q])/double(n) << endl;
	}

}

int main(){
	
	srand48(439438);
	geraFotoes();
	cout << "Corri" << endl;
	return 0;
}






