#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MCOLS_MAX 30
int inicialitza_tauler(char nom_fitxer[], int taulell[][MCOLS_MAX], int *nfil, int *ncol)
{
   int retorna, i, j;
   FILE *fit;
   fit = fopen(nom_fitxer, "r");
   if (fit==NULL)
   {
       retorna=-3;
   }
   else
   {
       if (fscanf(fit, "%d", nfil) != 1 || fscanf(fit, "%d", ncol) != 1)
       {
           retorna=-2;       /*comprovo que l'archiu no estigue buit*/
       }
       else
       {
           for (i=0; i<*nfil; i++)
           {
               for (j=0; j<*ncol; j++)
               {
                    fscanf(fit, "%d", &taulell[i][j]);  /*guardo l'archiu a la taula*/
               }
           }
           retorna=0;
       }
       fclose(fit);
   }
   return(retorna);
}
void calcul_nombre_vaixells(int taulell[][MCOLS_MAX], int nfil, int ncol, int fil_vaixells[], int col_vaixells[])
{
    int i, j;
    for (i = 0; i < nfil; i++)
    {
        fil_vaixells[i] = 0;        /*inicialitzo taules a 0*/
    }
    for (j = 0; j < ncol; j++)
    {
        col_vaixells[j] = 0;
    }
    for (i=0; i<nfil; i++)
    {
        for (j=0; j<ncol; j++)
        {
            if (taulell[i][j]==2||taulell[i][j]==-2)
            {
                fil_vaixells[i]++;              /*compto nombre de vaixells per fila tan ocults com visibles*/
            }
        }
    }
    for (j=0; j<ncol; j++)
    {
        for (i=0; i<nfil; i++)
        {
            if (taulell[i][j]==2||taulell[i][j]==-2)
            {
                col_vaixells[j]++;        /*compto nombre de vaixells per columna tan ocults com visibles*/
            }
        }
    }
}
void pinta_taulell(int taulell[][MCOLS_MAX], int fil_vaixells[], int col_vaixells[], int nfil, int ncol)
{
    int i, j, numero_fila, numero_columna;
    numero_fila=1;
    numero_columna=1;
    printf("  ");/*imprimeixo un espai per cuadrar els numeros*/
    for(i=0; i<ncol; i++)
    {
        printf(" %d ", numero_columna);
        numero_columna++;              /*escric el nombre de cada columna*/
    }
    printf("\n");
    for (i=0; i<nfil; i++)
    {
        printf("%d ", numero_fila); /*escric el nombre de cada fila*/
        numero_fila++;
        for(j=0; j<ncol; j++)           /*imprimeixo el taulell*/
        {
            if(taulell[i][j]==1)
            {
                printf(" - ");
            }
            else
            {
                if (taulell[i][j]==2)
                {
                    printf(" x ");
                }
                else
                {
                    printf(" . ");
                }
            }
        }
        printf(" %d\n", fil_vaixells[i]);
    }
    printf("  ");
    for (j=0; j<ncol; j++)                  /*imprimeixo files i columnes*/
    {
        printf(" %d ", col_vaixells[j]);
    }
    printf("\n");
}
int comprova_resposta(int taulell[][MCOLS_MAX], int i, int j, int *aigua, int *error, int *trets)
{
    bool fi;
    int retorna;
    fi=false;
    if (taulell[i-1][j-1]<0)            /*comptem trets a l'aigua i trets als vaixells*/
    {
        if (taulell[i-1][j-1]==-1)
        {
            (*aigua)++;
            (*trets)++;
        }
        else
        {
            (*trets)++;
        }
        taulell[i-1][j-1]=taulell[i-1][j-1]*(-1);
        retorna=0;
        fi=true;
    }
    if (!fi)
    {
        if(taulell[i-1][j-1]>0)    /*comptem errors i avisem de que el taulell no necessita modificaci�*/
        {
            retorna=-1;
            (*error)++;
        }
    }
    return(retorna);
}
int comprova_nombre_vaixells(int taulell[][MCOLS_MAX], int fil_vaixells[], int nfil, int ncol)
{
    int suma, retorna, i, j;
    bool fi;
    fi=false;
    for (i=0; i<nfil; i++)
    {
        if(!fi)
        {
            suma=0;
            for(j=0; j<ncol; j++)
            {
                if(taulell[i][j]==2)
                {
                    suma++;
                }
            }
            if(fil_vaixells[i]!=suma)       /*comparem el nombre de vaixells visibles amb el nombre de vaixells*/
            {
                retorna=0;
                fi=true;
            }
        }
    }
    if(!fi)
    {
        retorna=-1;
    }
    return(retorna);
}
int main()
{
    int taulell[MCOLS_MAX][MCOLS_MAX];
    int fil_vaixells[MCOLS_MAX];
    int col_vaixells[MCOLS_MAX];
	char nom_fitxer[]= "Vaixells.txt";
    int nfil, ncol, i, j, error, correcte, fi, aigua, incorrecte, trets;
    bool final;
    FILE *fit;
    final=false;
    trets=0;
    aigua=0;
    incorrecte=0;
    error=inicialitza_tauler(nom_fitxer, taulell, &nfil, &ncol);
    if (error==-3||error==-2)
    {
        printf("Hi ha un error amb l'arxiu\n");
    }
    else
    {
        calcul_nombre_vaixells(taulell, nfil, ncol, fil_vaixells, col_vaixells);
        pinta_taulell(taulell, fil_vaixells, col_vaixells, nfil, ncol);
        while (!final)
        {
            printf("Escriu les coordenades d'on creus que hi ha un vaixell, primer introdueix el nombre de fila i despr�s la columna\n");
            scanf("%d", &i);
            scanf("%d", &j);
            while (i < 0 || i > nfil || j < 0 || j > ncol)   /*comprovem que els parametres siguin correctes*/
            {
                printf("Coordenades fora de rang! Intenta-ho de nou.\n");
                printf("Escriu les coordenades d'on creus que hi ha un vaixell, primer introdueix el nombre de fila i despr�s la columna\n");
                scanf("%d", &i);
                scanf("%d", &j);
            }
            correcte=comprova_resposta(taulell, i, j, &aigua, &incorrecte, &trets); /*mirem si fa falta modficar el taulell*/
            if (correcte==-1)
            {
                printf("Error:La casella seleccionada ja era visible!.\n");
            }
            else
            {
                fi=comprova_nombre_vaixells(taulell, fil_vaixells, nfil, ncol); /*mirem si el joc ja ha acabat*/
                pinta_taulell(taulell, fil_vaixells, col_vaixells, nfil, ncol); /*modifiquem el taulell*/
                if(fi==-1)
                {
                    final=true;
                }
            }
        }
        printf("Has tingut %d errors, %d dispars a l'aigua i %d trets.\n", incorrecte, aigua, trets);  /*informem amb els trets, aigues i errors*/
    }
return(0);
}

