#include<iostream>
#include<fstream>

using namespace std;

void Print_lattice (int *vlat, const int &vlx, const int &vly, const int &vwidth, const int &vheight, const char* vfilename="output.ppm")
{
  int  i, j, k, l;
  int vw= vwidth/vlx, vh=vheight/vly;
  int r[5], g[5], b[5];
  
  int const VAZIO			= 0;
  int const ARVORE		 	= 1;
  int const PRESTES_A_ARDER	= 2;
  int const ARDER 			= 3;
  int const ARDIDO			= 4; 

  //white
  r[VAZIO]= 255; 
  g[VAZIO]= 255; 
  b[VAZIO]= 255; 
  
  //green
  r[ARVORE]=   0; 
  g[ARVORE]= 255; 
  b[ARVORE]=   0; 
  
  //blue
  r[PRESTES_A_ARDER]=   0; 
  g[PRESTES_A_ARDER]=   0; 
  b[PRESTES_A_ARDER]= 255; 
  
  //red
  r[ARDER]= 255; 
  g[ARDER]=   0; 
  b[ARDER]=   0; 
  
  //black
  r[ARDIDO]= 0; 
  g[ARDIDO]= 0; 
  b[ARDIDO]= 0; 


  ofstream out (vfilename);

  out << "P3" << endl;
  out << vw*vlx << " " << vh*vly << endl;
  out << "255" << endl;

  for (i=vly-1; i>=0; i--)
    for (j=0; j<vh; j++)
      for (k=0; k<vlx; k++)
      {
        for (l=0; l<vw; l++)
        { out << r[vlat[k+i*vlx]] << " " << g[vlat[k+i*vlx]] << " " << b[vlat[k+i*vlx]] << " ";
        }
      } 
      out << endl;

  out.close ();
}
