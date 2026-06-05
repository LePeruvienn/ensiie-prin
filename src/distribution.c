#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <distribution.h>
#include <assert.h> 

#define M_PI 3.14159265358979323846
#define eps 1e-9

float uniform (float a, float b) {
    return a + (b - a) * ((float)rand() / RAND_MAX); 
}

// A partir de loi uniforme, je peux la transformer en d'autres loi

float normal (float mu, float sigma){
    float result;

    float u1 = uniform(0,1);
    float u2 = uniform(0,1); // Création des deux lois uniformes 

    while(u1 == 0){
        u1 = uniform(0,1);
    } // Fais en sorte que la loi uniforme soit différente de 0 car log(0) n'existe pas

    float constante = sqrt(-2*log(u1));

    result = constante * cos(2*M_PI*u2); // Transformation de Box-Muller 
    result = mu + sigma * result; // Application des coefficients spécifiques

    return result;
}

float exponential(float k){
    float u1 = uniform(0,1);
    while(u1 == 0){
        u1 = uniform(0,1); 
    } // Fais en sorte que la loi uniforme soit différente de 0 car log(0) n'existe pas
    return -1.0/k*log(u1); // Inverse de la fonction de répartition exponentielle 
}

float discrete(int n, float t[], float p[]){
    assert(n>=1);
    float total = 0;
    float cumul = 0;

    for (int i=0;i<n;i++){
        total+=p[i];
        if (p[i] <0){
            //fprintf(stderr, "Probabilité < 0. ERREUR\n");
            exit(1); // Vérifie si on a des valeurs négatives parmis les probabilités
        }
    
    }
    if (fabs(total-1) > eps){ // Permet de voir si la somme des probas ~= 1 
        //fprintf(stderr, "Somme des probabilités différent à 1\n");
        exit(1);
    }
    float u1 = uniform(0,1);
    for (int i =0; i<n;i++){
        cumul += p[i];
        if (u1<=cumul){
            return t[i];
        }
    }
    exit(1);
}
