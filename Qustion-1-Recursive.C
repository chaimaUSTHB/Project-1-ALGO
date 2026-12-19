#include<stdio.h>
#include <time.h>

void hanoiRecursive(int n,char source,char destination,char auxiliary,int afficher){
    if(n==1){
        if(afficher)
            printf("Move disk 1 from %c->%c\n",source,destination);
        return;
    }

    hanoiRecursive(n-1,source,auxiliary,destination,afficher);

    if(afficher)
        printf("Move disk %d from %c->%c\n",n,source,destination);

    hanoiRecursive(n-1,auxiliary,destination,source,afficher);
}

int main(){
    int n;
    clock_t start, end;
    double time_taken;

    printf("Enter the number of disks:");
    scanf("%d",&n);

    if(n<=0){
        printf("Please enter a positive number of disk.\n");
        return 1;
    }

    printf("\nSolution for %d disks:\n",n);

    hanoiRecursive(n,'A','C','B',1);

    printf("\n===== Recursive Execution Time =====\n");

    for(int i=3; i<=11; i++){

        start = clock();

        for(int j=0; j<1000000; j++){
            hanoiRecursive(i,'A','C','B',0);
        }

        end = clock();

        time_taken = (double)(end - start) / CLOCKS_PER_SEC;
         if(time_taken > 600.0){
            printf("Execution time exceeded 10 minutes. Terminating process.\n");
            return 0;
          }
        printf("Number of disks = %d | Execution time = %.6f seconds\n",
               i, time_taken);
    }

    return 0;
}
