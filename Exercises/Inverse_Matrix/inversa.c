//Objetivo
//O objetivo deste trabalho é implementar o Método da Fatoração LU
//com Pivoteamento Parcial para encontrar a inversa de matrizes.

//Especificação do Programa
//O programa inversa  recebe como entrada a dimensão n da matriz 
//nxn e os elementos da matriz. O programa deve imprimir na tela a
//inversa da matriz. 

//ERROS:
/// professor colocou tudo na mesma matriz, não quebrou literalmente em duas
int decompor_LU (double **A, int n) {
    //declara e inicializa matriz L
    double **mL;
    if (!(mL = calloc(n * sizeof(double))))
        exit(1);

    for (int i = 0; i < n; i++)
        if (!(mL[i] = calloc(n * sizeof(double))))
        exit(1);
    //----------------------------

    //pivoteamento
    for (int i = 0; i < n; ++i) {
        int iMax = i;

        for (int k = i+1; k < n; ++k)
            if (fabs(A[k][i]) > fabs(A[iMax][i]))
	            iMax = k;

        if (iMax != i) {
        double *tmp, aux;
      
        tmp = A[i];
        A[i] = A[iMax];
        A[iMax] = tmp;

        aux = b[i];
        b[i] = b[iMax];
        b[iMax] = aux;
    }


    for (int k = i+1; k < n; ++k) {
        
        double m = A[k][i] / A[i][i]; //encontra o m!

        mL[i][i] = 1;
        mL[k][i] = m;

        //

        A[k][i]  = 0.0; //zera coeficiente da vez

        for (int j = i+1; j < n; ++j) //multplica os outros coeficientes da mesma linha
            A[k][j] -= A[i][j]*m;
    }
  }
}

int main () {
    int n;
    double **m;

    scanf(%d, &n);

    if (!(m = malloc(n * sizeof(double))));
        return 1;
    
    for (int i = 0; i < n; i++)
        if (!(m[i] = malloc(n * sizeof(double))));
        return 1;

    //professor fez outra forma de organizar matriz
    for (i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf(%f, &(m[i][j]));

    

}