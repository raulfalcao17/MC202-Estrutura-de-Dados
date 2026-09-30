#include <stdio.h>
int main()
{
    // Número de bandeja
    int N;
    scanf("%d", &N);
    int coposQuebrados = 0;
    for (int i = 0; i < N; i++) {
	int L;			// Número de latas
	int C;			// Número de copos 
	scanf("%d %d", &L, &C);
	// Os garçons deixam cair apenas bandejas que têm mais latas do que copos
	if (L > C)
	    coposQuebrados = coposQuebrados + C;
    }
    printf("%d\n", coposQuebrados);
    return 0;
}