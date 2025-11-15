#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>

int NumOfFiles = 20;

void FilterA ();
void FilterB ();
void FilterC ();
void FilterD ();

int main () {

    char filter;
    printf("MultiProcessing Approach:\n\n");
    printf("Enter Filter:\na.Region\nb.Country\nc.Item Type\nd.Sales Channel\n");
    
    scanf("%c", &filter);
    
    switch (filter){
    
        case 'a': FilterA ();
                  break;
                  
        case 'b': FilterB ();
                  break;
                  
        case 'c': FilterC ();
                  break;
                  
        case 'd': FilterD ();
                  break;
                  
        default:  printf("Invalid Choice!");
                  return 1;
    
    }
    
    return 0;    

}


void FilterA() {

    char subFilter[60];
    printf("Enter Region:\n");
    scanf("%59s", subFilter);
    
    int NumOfChildren = 0;
    //to get number of child processes from the user 
    printf("Enter Number of Child Processes:\n");
    scanf("%d", &NumOfChildren);
    int FilesPerChild = NumOfFiles / NumOfChildren;

    //shared memory for results from children
    int *ChildOrders = mmap(NULL, NumOfChildren * sizeof(int),
                       PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    double *ChildRevenues = mmap(NULL, NumOfChildren * sizeof(double),
                            PROT_READ | PROT_WRITE,
                            MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    double *ChildProfits = mmap(NULL, NumOfChildren * sizeof(double),
                           PROT_READ | PROT_WRITE,
                           MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv"; 
    FILE* f;
    
    
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    //loop to create the wanted number of child processes 
    for (int j=0; j<NumOfChildren; j++){
    
        pid_t pid = fork();//creates child process
        //if creation of child failed exit
        if (pid < 0) {
            printf("Child Process No: %d Creation Has Failed!\n",j+1);
            return;
        }

        if (pid == 0) {
        
              //assigning start and end files for each child
              int startFile = j * FilesPerChild;
              int endFile = startFile + FilesPerChild;
              //for the last child assign the rest of the files 
              if (j == NumOfChildren - 1)
                  endFile = NumOfFiles;

              int ChildOrdersNo = 0;
              double ChildRevenue = 0;
              double ChildProfit = 0;
      
        
      
        //looping through the files 
        for (int i = startFile; i < endFile; i++) {
            fileName[24] = incrementedChar + i;
            f = fopen(fileName, "r");
            
            if (f == NULL) {
                printf("Failed To Open File: %s\n", fileName);
                return;
            }
            
            printf("FILE: %s Opened Successfully\n", fileName);
            
            char Region[60];
            double RowRevenue;
            double RowProfit;
            
            char line[1024];  
            fgets(line, sizeof(line), f);
            
            
            while (fscanf(f, "%*c%59[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%lf,%*[^,],%lf%*c", Region, &RowRevenue, &RowProfit) != EOF) {
            
                if (strcmp(subFilter, Region) == 0) {
                    ChildOrdersNo++;
                    ChildRevenue += RowRevenue;
                    ChildProfit += RowProfit;
                }
            }
            
            fclose(f);
          }
          //storing the result of each child into its memory
          ChildOrders [j] = ChildOrdersNo;
          ChildRevenues [j] = ChildRevenue;
          ChildProfits [j] = ChildProfit;
          
          exit (0);
      }
    
    }
    //waiting for all the child processes to finish
    for (int i = 0; i < NumOfChildren; i++) wait(NULL);

    
    int TotalOrdersNo = 0;
    double TotalRevenue = 0;
    double TotalProfit = 0;
    //calculating final results 
    for (int i = 0; i < NumOfChildren; i++) {
        TotalOrdersNo += ChildOrders[i];
        TotalRevenue += ChildRevenues[i];
        TotalProfit += ChildProfits[i];
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);// end of timer
    
    //freeing the memory 
    munmap(ChildOrders, NumOfChildren * sizeof(int));
    munmap(ChildRevenues, NumOfChildren * sizeof(double));
    munmap(ChildProfits, NumOfChildren * sizeof(double));
    
    //calculates the time in seconds with nano second precision
    double elapsed = (end.tv_sec - start.tv_sec)
                   + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n", TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    FILE* R = fopen("./files/results.txt", "a");
    
    fprintf(R,"\nMultiProcessing Approach - Filter: a - SubFilter: %s - Number of Children: %d\nResults:\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n",subFilter, NumOfChildren, TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    fclose(R);
    
}

void FilterB() {

    char subFilter[60];
    printf("Enter Country:\n");
    scanf("%59s", subFilter);
    
    int NumOfChildren = 0;
    
    printf("Enter Number of Child Processes:\n");
    scanf("%d", &NumOfChildren);
    int FilesPerChild = NumOfFiles / NumOfChildren;

    // Shared memory for results from two children
    int *ChildOrders = mmap(NULL, NumOfChildren * sizeof(int),
                       PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    double *ChildRevenues = mmap(NULL, NumOfChildren * sizeof(double),
                            PROT_READ | PROT_WRITE,
                            MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    double *ChildProfits = mmap(NULL, NumOfChildren * sizeof(double),
                           PROT_READ | PROT_WRITE,
                           MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv"; 
    FILE* f;
    
    
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    for (int j=0; j<NumOfChildren; j++){
    
        pid_t pid = fork();

        if (pid < 0) {
            printf("Child Process Creation Has Failed");
            return;
        }

        if (pid == 0) {
              
              int startFile = j * FilesPerChild;
              int endFile = startFile + FilesPerChild;
              
              if (j == NumOfChildren - 1)
                  endFile = NumOfFiles;

              int ChildOrdersNo = 0;
              double ChildRevenue = 0;
              double ChildProfit = 0;
      
        
      
      
        for (int i = startFile; i < endFile; i++) {
            fileName[24] = incrementedChar + i;
            f = fopen(fileName, "r");
            
            if (f == NULL) {
                printf("Failed To Open File: %s\n", fileName);
                return;
            }
            
            printf("FILE: %s Opened Successfully\n", fileName);
            
            char Country[60];
            double RowRevenue;
            double RowProfit;
            
            char line[1024];  
            fgets(line, sizeof(line), f);
            
            
            while (fscanf(f, "%*c%*[^,],%59[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%lf,%*[^,],%lf%*c", Country, &RowRevenue, &RowProfit) != EOF) {
            
                if (strcmp(subFilter, Country) == 0) {
                    ChildOrdersNo++;
                    ChildRevenue += RowRevenue;
                    ChildProfit += RowProfit;
                }
            }
            
            fclose(f);
          }
          
          ChildOrders [j] = ChildOrdersNo;
          ChildRevenues [j] = ChildRevenue;
          ChildProfits [j] = ChildProfit;
          
          exit (0);
      }
    
    }
    
    for (int i = 0; i < NumOfChildren; i++) wait(NULL);


    int TotalOrdersNo = 0;
    double TotalRevenue = 0;
    double TotalProfit = 0;
    
    for (int i = 0; i < NumOfChildren; i++) {
        TotalOrdersNo += ChildOrders[i];
        TotalRevenue += ChildRevenues[i];
        TotalProfit += ChildProfits[i];
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);
    
    munmap(ChildOrders, NumOfChildren * sizeof(int));
    munmap(ChildRevenues, NumOfChildren * sizeof(double));
    munmap(ChildProfits, NumOfChildren * sizeof(double));

    double elapsed = (end.tv_sec - start.tv_sec)
                   + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n", TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    FILE* R = fopen("./files/results.txt", "a");
    
    fprintf(R,"\nMultiProcessing Approach - Filter: b - SubFilter: %s - Number of Children: %d\nResults:\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n",subFilter, NumOfChildren, TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    fclose(R);
}

void FilterC() {

    char subFilter[60];
    printf("Enter ItemType:\n");
    scanf("%59s", subFilter);
    
    int NumOfChildren = 0;
    
    printf("Enter Number of Child Processes:\n");
    scanf("%d", &NumOfChildren);
    int FilesPerChild = NumOfFiles / NumOfChildren;

    // Shared memory for results from two children
    int *ChildOrders = mmap(NULL, NumOfChildren * sizeof(int),
                       PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    double *ChildRevenues = mmap(NULL, NumOfChildren * sizeof(double),
                            PROT_READ | PROT_WRITE,
                            MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    double *ChildProfits = mmap(NULL, NumOfChildren * sizeof(double),
                           PROT_READ | PROT_WRITE,
                           MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv"; 
    FILE* f;
    
    
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    for (int j=0; j<NumOfChildren; j++){
    
        pid_t pid = fork();

        if (pid < 0) {
            printf("Child Process Creation Has Failed");
            return;
        }

        if (pid == 0) {
              
              int startFile = j * FilesPerChild;
              int endFile = startFile + FilesPerChild;
              
              if (j == NumOfChildren - 1)
                  endFile = NumOfFiles;

              int ChildOrdersNo = 0;
              double ChildRevenue = 0;
              double ChildProfit = 0;
      
        
      
      
        for (int i = startFile; i < endFile; i++) {
            fileName[24] = incrementedChar + i;
            f = fopen(fileName, "r");
            
            if (f == NULL) {
                printf("Failed To Open File: %s\n", fileName);
                return;
            }
            
            printf("FILE: %s Opened Successfully\n", fileName);
            
            char ItemType[60];
            double RowRevenue;
            double RowProfit;
            
            char line[1024];  
            fgets(line, sizeof(line), f);
            
            
            while (fscanf(f, "%*c%*[^,],%*[^,],%59[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%lf,%*[^,],%lf%*c", ItemType, &RowRevenue, &RowProfit) != EOF) {
            
                if (strcmp(subFilter, ItemType) == 0) {
                    ChildOrdersNo++;
                    ChildRevenue += RowRevenue;
                    ChildProfit += RowProfit;
                }
            }
            
            fclose(f);
          }
          
          ChildOrders [j] = ChildOrdersNo;
          ChildRevenues [j] = ChildRevenue;
          ChildProfits [j] = ChildProfit;
          
          exit (0);
      }
    
    }
    
    for (int i = 0; i < NumOfChildren; i++) wait(NULL);


    int TotalOrdersNo = 0;
    double TotalRevenue = 0;
    double TotalProfit = 0;
    
    for (int i = 0; i < NumOfChildren; i++) {
        TotalOrdersNo += ChildOrders[i];
        TotalRevenue += ChildRevenues[i];
        TotalProfit += ChildProfits[i];
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);
    
    munmap(ChildOrders, NumOfChildren * sizeof(int));
    munmap(ChildRevenues, NumOfChildren * sizeof(double));
    munmap(ChildProfits, NumOfChildren * sizeof(double));

    double elapsed = (end.tv_sec - start.tv_sec)
                   + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n", TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    FILE* R = fopen("./files/results.txt", "a");
    
    fprintf(R,"\nMultiProcessing Approach - Filter: c - SubFilter: %s - Number of Children: %d\nResults:\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n",subFilter, NumOfChildren, TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    fclose(R);
}

void FilterD() {

    char subFilter[60];
    printf("Enter SalesChannel:\n");
    scanf("%59s", subFilter);
    
    int NumOfChildren = 0;
    
    printf("Enter Number of Child Processes:\n");
    scanf("%d", &NumOfChildren);
    int FilesPerChild = NumOfFiles / NumOfChildren;

    // Shared memory for results from two children
    int *ChildOrders = mmap(NULL, NumOfChildren * sizeof(int),
                       PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    double *ChildRevenues = mmap(NULL, NumOfChildren * sizeof(double),
                            PROT_READ | PROT_WRITE,
                            MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    double *ChildProfits = mmap(NULL, NumOfChildren * sizeof(double),
                           PROT_READ | PROT_WRITE,
                           MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv"; 
    FILE* f;
    
    
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    for (int j=0; j<NumOfChildren; j++){
    
        pid_t pid = fork();

        if (pid < 0) {
            printf("Child Process Creation Has Failed");
            return;
        }

        if (pid == 0) {
              
              int startFile = j * FilesPerChild;
              int endFile = startFile + FilesPerChild;
              
              if (j == NumOfChildren - 1)
                  endFile = NumOfFiles;

              int ChildOrdersNo = 0;
              double ChildRevenue = 0;
              double ChildProfit = 0;
      
        
      
      
        for (int i = startFile; i < endFile; i++) {
            fileName[24] = incrementedChar + i;
            f = fopen(fileName, "r");
            
            if (f == NULL) {
                printf("Failed To Open File: %s\n", fileName);
                return;
            }
            
            printf("FILE: %s Opened Successfully\n", fileName);
            
            char SalesChannel[60];
            double RowRevenue;
            double RowProfit;
            
            char line[1024];  
            fgets(line, sizeof(line), f);
            
            
            while (fscanf(f, "%*c%*[^,],%*[^,],%*[^,],%59[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%lf,%*[^,],%lf%*c", SalesChannel, &RowRevenue, &RowProfit) != EOF) {
            
                if (strcmp(subFilter, SalesChannel) == 0) {
                    ChildOrdersNo++;
                    ChildRevenue += RowRevenue;
                    ChildProfit += RowProfit;
                }
            }
            
            fclose(f);
          }
          
          ChildOrders [j] = ChildOrdersNo;
          ChildRevenues [j] = ChildRevenue;
          ChildProfits [j] = ChildProfit;
          
          exit (0);
      }
    
    }
    
    for (int i = 0; i < NumOfChildren; i++) wait(NULL);


    int TotalOrdersNo = 0;
    double TotalRevenue = 0;
    double TotalProfit = 0;
    
    for (int i = 0; i < NumOfChildren; i++) {
        TotalOrdersNo += ChildOrders[i];
        TotalRevenue += ChildRevenues[i];
        TotalProfit += ChildProfits[i];
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);
    
    munmap(ChildOrders, NumOfChildren * sizeof(int));
    munmap(ChildRevenues, NumOfChildren * sizeof(double));
    munmap(ChildProfits, NumOfChildren * sizeof(double));

    double elapsed = (end.tv_sec - start.tv_sec)
                   + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n", TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    FILE* R = fopen("./files/results.txt", "a");
    
    fprintf(R,"\nMultiProcessing Approach - Filter: d - SubFilter: %s - Number of Children: %d\nResults:\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n",subFilter, NumOfChildren, TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    fclose(R);
}

