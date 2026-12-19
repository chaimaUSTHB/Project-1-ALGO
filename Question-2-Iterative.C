#include<stdio.h>
#include<math.h>
#include<time.h>

typedef struct{
    int top;
    int array[100];
}Stack;

void push(Stack *s,int disk){
    s->top=s->top +1;
    s->array[s->top]=disk;
}

int isEmpty(Stack *s){
    if(s->top==-1){
        return 1;
    }else{
        return 0;
    }
}

int pop(Stack *s){
    if(isEmpty(s)){
        return -1;
    }
    int disk=s->array[s->top];
    s->top=s->top -1;
    return disk;
}

void moveBetween(Stack *s1,Stack *s2,char name1,char name2,int afficher){
    int disk1=pop(s1);
    int disk2=pop(s2);

    if(disk1==-1){
        push(s1,disk2);
        if(afficher)
            printf("Move disk %d from %c->%c\n",disk2,name2,name1);

    }else if(disk2==-1){
        push(s2,disk1);
        if(afficher)
            printf("Move disk %d from %c->%c\n",disk1,name1,name2);

    }else if(disk1>disk2){
        push(s1,disk1);
        push(s1,disk2);
        if(afficher)
            printf("Move disk %d from %c->%c\n",disk2,name2,name1);

    }else{
        push(s2,disk2);
        push(s2,disk1);
        if(afficher)
            printf("Move disk %d from %c->%c\n",disk1,name1,name2);
    }
}

void hanoiIterative(int n,int afficher){
    Stack src,aux,des;
    src.top=-1;
    aux.top=-1;
    des.top=-1;

    char s='A',a='B',d='C';

    if(n%2==0){
        char temp=d;
        d=a;
        a=temp;
    }

    for(int i=n;i>=1;i--){
        push(&src,i);
    }

    int totalMoves = pow(2,n)-1;

    for(int i=1;i<=totalMoves;i++){
        if(i%3==1){
            moveBetween(&src,&des,s,d,afficher);
        }else if(i%3==2){
            moveBetween(&src,&aux,s,a,afficher);
        }else{
            moveBetween(&aux,&des,a,d,afficher);
        }
    }
}

int main(){
    int n;
    clock_t start, end;
    double time_taken;

    printf("Enter the number of disks:");
    scanf("%d",&n);

    if(n<=0 || n>100){
        printf("please enter a valid number of disk(1 to 100).\n");
        return 1;
    }

    printf("\nIterative solution for %d disks:\n",n);
    hanoiIterative(n,1);

    printf("\nExecution time:\n");

    for(int i=3;i<=11;i++){

        start=clock();

        for(int j=0;j<1000000;j++){
            hanoiIterative(i,0);
        }

        end=clock();

        time_taken=(double)(end-start)/CLOCKS_PER_SEC;

        if(time_taken>600){
            printf("Execution time exceeded 10 minutes. Terminating process.\n");
            return 0;
        }

        printf("Number of disks = %d | Execution time = %.6f seconds\n", i,time_taken);
    }

 return 0;
}