#include <stdio.h>
#include <stdlib.h>


int main (){
    printf ("Operating Systems Project\n");
    int op = 0;
    while (op != 4){
    
        printf("Pick an Approach:\n"); //Menu to pick the processing approach 
        printf("1- Naive Approach\n2- MultiProcessing Approach\n3- MultiThreading Approach\nTo Exit Press 4\n");
        scanf ("%d", &op);
        
        switch (op){
        
            case 1: system("gcc naive.c -o naive");//compiling the naive file
                    system("./naive");//running the file
                    break;
                    
            case 2: system("gcc mp.c -o mp");//compiling the multiprocessing file
                    system("./mp");//running the file
                    break;
                    
            case 3: system("gcc mth.c -o mth");//compiling the multithreading file
                    system("./mth");//running the file
                    break;
                    
            case 4: break;
            
            default: printf("Invalid Choice! Try Again\n");
      }
  }

  return 0;
  
}
