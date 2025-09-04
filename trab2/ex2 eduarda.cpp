#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <stdlib.h>
#include "latticeview.h"
#include <algorithm>

using namespace std;

#define ImageWidth 1000
#define ImageHeight 1000

#define GerarAgregado for (int item = 0; item < Lx * Ly; item++) {if (drand48() < p){matriz[item] = arvore;}else {matriz[item] = vazio;}}
#define Queimar_Linha_1 for (int site = 0; site < Lx; site++){if (matriz[site] == arvore) {matriz[site] = queimando;}}
//oi, não tenho a certeza de como funciona o define mas acho que ele simplesmente substitui 
//o nome pelo que tem escrito á frent, assim fiz o codigo mais legivel pq estas partes nao tem erros 

srand48(7979);

int indexes(int column, int row, int Lx)
{
	return column + row * Lx;  
}


int pbc(int coordenada, int comprimento)
{
	if (coordenada >= comprimento)
	{
		return(coordenada - comprimento);
	}
	if (coordenada < 0)
	{
		return(coordenada + comprimento);
	} else {

		return (coordenada); 
	} 
}


void floresta(int L)
{
	int vazio = 0;
	int arvore = 1;
	int queimando = 2;
	int prox = 3;
	int queimado = 4;

	int Lx = L;   
	int Ly = L;

	int matriz[Lx * Ly];

	ofstream data_234b("data_234b.txt");
	data_234b << "#L = 32" << "\n" << "#p frac" << "\n" << endl;

	for (double p = 0.00; p < 1.02; p = p+0.02)    //parece-me um exagero de numeros, podes fazer menos densidade nas partes que importam menos
	{
		int frac = 0;	

		for (int counter = 0; counter < 1000; counter++)
		{			
			bool incendio = true;
			int contaIncendio = 0;

			bool agregado = false;
			int contaAgregado = 1;

			//condições iniciais
			GerarAgregado
			Queimar_Linha_1


			//segunda e terceira etapa do método

			while (incendio)
			{
				//para cada casa
				for (int linha = 0; linha < Ly; linha++)
				{
					for (int coluna = 0; coluna < Lx; coluna++)
					{
						//se casa contem uma arvore
						if (matriz[indexes(coluna, linha, Lx)] == arvore)
						{
							
							//esquerda
							if (coluna!=0 && matriz[indexes(coluna - 1, linha, Lx)] == queimando)
							{
								matriz[indexes(coluna, linha, Lx)] = prox;
							}
							//direita
							else if (coluna !=Lx && matriz[indexes(coluna + 1, linha, Lx)] == queimando)
							{
								matriz[indexes(coluna, linha, Lx)] = prox;
							}
							//baixo
							else if (linha !=0 && matriz[indexes(coluna, linha - 1, Lx)] == queimando)
							{
								matriz[indexes(coluna, linha, Lx)] = prox;
							}
							//cima
							else if (linha !=Ly && matriz[indexes(coluna, linha + 1, Lx)] == queimando)
							{
								matriz[indexes(coluna, linha, Lx)] = prox;
							}

						}

					}
				}

				//para cada casa 
				for (int linha = 0; linha < Ly; linha++)
				{
					for (int coluna = 0; coluna < Lx; coluna++)
					{
						//se QUEIMANDO passa a QUEIMADO
						if (matriz[indexes(coluna, linha, Lx)] == queimando)
						{
							matriz[indexes(coluna, linha, Lx)] = queimado;
						}

						//se PROX passa a QUEIMANDO
						if (matriz[indexes(coluna, linha, Lx)] == prox)
						{
							matriz[indexes(coluna, linha, Lx)] = queimando;
						}
					}
				}

				//analisar agregado   //troquei a ordem mas agora começa no 1 por isso está igual
				
				//verifica se diciona
				for (int coluna = 0; coluna < Lx; coluna++)
				{
					if (matriz[coluna + (Ly - 1) * Lx] == queimando)
					{
						agregado = true;
					}
				}
				
				//adiciona se for caso disso
				if (!agregado)
				{
					contaAgregado += 1;      
				}
				
				
				//analisar incendio 
				
				//verificar se o incendio acabou         //mudei isto para ser mais eficiente 
				incendio = false;
				for (int posicao = 0; posicao < Lx*Ly; posicao++)
				{
					if (matriz[posicao] == queimando) {
						incendio = true;
						break;
					}
				} 

				contaIncendio += 1;

			}//Fecha while
			
			if (agregado)
			{
				frac += 1;
			}
		
		}//Fecha contador

		data_234b << p << "\t" << (double) frac/ (double) 1000 << endl;

	}//Fecha p
		
}


void floresta2(int L, double p)
{
	int vazio = 0;
	int arvore = 1;
	int queimando = 2;
	int prox = 3;
	int queimado = 4;

	int Lx = L;   
	int Ly = L;

	int matriz[Lx * Ly];

	ofstream data_234b("data_234b.txt");
	data_234b << "#L = 32" << "\n" << "#p frac" << "\n" << endl;

	int frac = 0;

	for (int counter = 0; counter < 1000; counter++)
	{		
		bool incendio = true;
		int contaIncendio = 0;

		bool agregado = false;
		int contaAgregado = 1;
		

		//condições iniciais
		GerarAgregado
		Queimar_Linha_1

		//segunda e terceira etapa do método

		while (incendio)
		{
			//para cada casa
			for (int linha = 0; linha < Ly; linha++)
			{
				for (int coluna = 0; coluna < Lx; coluna++)
				{
					//se casa contem uma arvore
					if (matriz[indexes(coluna, linha, Lx)] == arvore)
					{
						
						//esquerda
						if (coluna!=0 && matriz[indexes(coluna - 1, linha, Lx)] == queimando)
						{
							matriz[indexes(coluna, linha, Lx)] = prox;
						}
						//direita
						else if (coluna !=Lx && matriz[indexes(coluna + 1, linha, Lx)] == queimando)
						{
							matriz[indexes(coluna, linha, Lx)] = prox;
						}
						//baixo
						else if (linha !=0 && matriz[indexes(coluna, linha - 1, Lx)] == queimando)
						{
							matriz[indexes(coluna, linha, Lx)] = prox;
						}
						//cima
						else if (linha !=Ly && matriz[indexes(coluna, linha + 1, Lx)] == queimando)
						{
							matriz[indexes(coluna, linha, Lx)] = prox;
						}

					}

				}
			}

			//para cada casa 
			for (int linha = 0; linha < Ly; linha++)
			{
				for (int coluna = 0; coluna < Lx; coluna++)
				{
					//se QUEIMANDO passa a QUEIMADO
					if (matriz[indexes(coluna, linha, Lx)] == queimando)
					{
						matriz[indexes(coluna, linha, Lx)] = queimado;
					}

					//se PROX passa a QUEIMANDO
					if (matriz[indexes(coluna, linha, Lx)] == prox)
					{
						matriz[indexes(coluna, linha, Lx)] = queimando;
					}
				}
			}

			//analisar agregado   //troquei a ordem mas agora começa no 1 por isso está igual
			
			//verifica se diciona
			for (int coluna = 0; coluna < Lx; coluna++)
			{
				if (matriz[coluna + (Ly - 1) * Lx] == queimando)
				{
					agregado = true;
				}
			}
			
			//adiciona se for caso disso
			if (!agregado)
			{
				contaAgregado += 1;      
			}
			
			
			//analisar incendio 
			
			//verificar se o incendio acabou         //mudei isto para ser mais eficiente 
			incendio = false;
			for (int posicao = 0; posicao < Lx*Ly; posicao++)
			{
				if (matriz[posicao] == queimando) {
					incendio = true;
					break;
				}
			} 

			contaIncendio += 1;

		}//Fecha while
		
		if (agregado)
		{
			frac += 1;
		}
	
	}//Fecha contador

	data_234b << p << "\t" << (double) frac/ (double) 1000 << endl;

}


int main() {
	floresta(32);	
	
	int L = 32; 
	
	
	//eu gosto mais e isto feito assim, chamar a fc muitas vezes e poder usar sempre a mesma em vez de ter fcs dif para cada coisa que faço 
	//agora decide como queres fazer, podes sempre mudar o passo do de cima para dar mais densidade mas fazes muitas contas desnecessárias 

	//opcao 1
	//// grafico com pontos uniforme/ distrib p/ prob
	// for(double prob = 0; prob < 1.0; prob += 0.05)   
	// {
		// floresta2(L, prob);
	// }
	
	//opcao 2
	//grafico com mais ponto à volta de um certo valor, neste caso o valor de 0.5 q eu tenho ideia devia ser a prob critica 
	for(double prob = 0; prob < 0.45; prob += 0.05)
	{
		floresta2(L, prob);
	}
		
	for(double prob = 0.45; prob < 0.55; prob += 0.01)
	{
		floresta2(L, prob);
	}
	
	for(double prob = 0.55; prob < 1; prob += 0.05)
	{
		floresta2(L, prob);
	}
}









