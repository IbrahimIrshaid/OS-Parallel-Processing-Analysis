#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <pthread.h> 

int NumOfFiles = 20;

typedef struct {
    int startFile;
    int endFile;
    char subFilter [60];
    int ThreadOrders;
    double ThreadRevenue;
    double ThreadProfit;
} ThreadData;

void ThreadCreator (char filter, char *subFilter);

void* FilterA (void* parm);
void* FilterB (void* parm);
void* FilterC (void* parm);
void* FilterD (void* parm);

int main () {

    char filter;
    printf("MultiThreading Approach:\n\n");
    printf("Enter Filter:\na.Region\nb.Country\nc.Item Type\nd.Sales Channel\n");
    
    scanf("%c", &filter);
    
    char subFilter[60];
    
    switch (filter){
    
        case 'a': printf("Enter Region:\n");
                  scanf("%59s", subFilter);
                  ThreadCreator (filter, &subFilter);
                  break;
                  
        case 'b': printf("Enter Country:\n");
                  scanf("%59s", subFilter);
                  ThreadCreator (filter, &subFilter);
                  break;
                  
        case 'c': printf("Enter Item Type:\n");
                  scanf("%59s", subFilter);
                  ThreadCreator (filter, &subFilter);
                  break;
                  
        case 'd': printf("Enter Sales Channel:\n");
                  scanf("%59s", subFilter);
                  ThreadCreator (filter, &subFilter);
                  break;
                  
        default:  printf("Invalid Choice!");
                  return 1;
    
    }
    
    return 0;    

}
/*function to create threads, assign each thread files, assign it to the suitable filter function,
calculates time elapsed, calculates the results and prints them onto the results file*/
void ThreadCreator (char filter, char *subFilter){
  
    //ask the user to enter the wanted number of threads
    int NumOfThreads = 0;
    printf("Enter Number of Threads:\n");
    scanf("%d", &NumOfThreads);
    
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);//start timer
    
    //array of threads 
    pthread_t Threads [NumOfThreads];
    ThreadData ThreadParameters [NumOfThreads];
    
    int FilesPerThread = NumOfFiles/NumOfThreads;
    
    for(int i=0; i<NumOfThreads; i++){
    
       ThreadParameters[i].startFile = i * FilesPerThread;
       ThreadParameters[i].endFile = ThreadParameters[i].startFile + FilesPerThread; 
       if (i == NumOfThreads - 1)
                  ThreadParameters[i].endFile = NumOfFiles;
                  
       strcpy(ThreadParameters[i].subFilter, subFilter);
       
       //setting the default thread attributes 
       pthread_attr_t attr;
       pthread_attr_init(&attr);
       
       //deciding what function to call based on the filter
       if (filter == 'a')
            pthread_create(&Threads[i], &attr, FilterA, &ThreadParameters[i]);
       else if (filter == 'b')
            pthread_create(&Threads[i], &attr, FilterB, &ThreadParameters[i]);
       else if (filter == 'c')
            pthread_create(&Threads[i], &attr, FilterC, &ThreadParameters[i]);
       else pthread_create(&Threads[i], &attr, FilterD, &ThreadParameters[i]);
        
    }
    //wait for all threads to exit
    for(int i=0; i<NumOfThreads; i++)
            pthread_join(Threads[i], NULL);
            
    int TotalOrdersNo = 0;
    double TotalRevenue = 0;
    double TotalProfit = 0;
    
    //calculates the final results
    for (int i = 0; i < NumOfThreads; i++) {
        TotalOrdersNo += ThreadParameters[i].ThreadOrders;
        TotalRevenue += ThreadParameters[i].ThreadRevenue;
        TotalProfit += ThreadParameters[i].ThreadProfit;
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);//end of timer 
    
    double elapsed = (end.tv_sec - start.tv_sec)
                   + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n", TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    FILE* R = fopen("./files/results.txt", "a");
    
    fprintf(R,"\nMultiThreading Approach - Filter: %c - SubFilter: %s - Number of Threads: %d\nResults:\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n", filter,subFilter, NumOfThreads, TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    fclose(R);
 
}


void* FilterA(void* parm) {
    
    ThreadData* data; 
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv"; 
    FILE* f;
    
    data = (ThreadData*)parm;
    
    data->ThreadOrders = 0;
    data->ThreadRevenue = 0;
    data->ThreadProfit = 0;
    

    for (int i = data->startFile; i < data->endFile; i++) {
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
            
            if (strcmp(data->subFilter, Region) == 0) {
                data->ThreadOrders++;
                data->ThreadRevenue += RowRevenue;
                data->ThreadProfit += RowProfit;
            }
        }
            
        fclose(f);
  }
  
  pthread_exit(0);
    
}

void* FilterB(void* parm) {
    
    ThreadData* data; 
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv"; 
    FILE* f;
    
    data = (ThreadData*)parm;
    
    data->ThreadOrders = 0;
    data->ThreadRevenue = 0;
    data->ThreadProfit = 0;
    

    for (int i = data->startFile; i < data->endFile; i++) {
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
            
            if (strcmp(data->subFilter, Country) == 0) {
                data->ThreadOrders++;
                data->ThreadRevenue += RowRevenue;
                data->ThreadProfit += RowProfit;
            }
        }
            
        fclose(f);
  }
    
}

void* FilterC(void* parm) {
    
    ThreadData* data; 
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv"; 
    FILE* f;
    
    data = (ThreadData*)parm;
    
    data->ThreadOrders = 0;
    data->ThreadRevenue = 0;
    data->ThreadProfit = 0;
    

    for (int i = data->startFile; i < data->endFile; i++) {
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
            
            if (strcmp(data->subFilter, ItemType) == 0) {
                data->ThreadOrders++;
                data->ThreadRevenue += RowRevenue;
                data->ThreadProfit += RowProfit;
            }
        }
            
        fclose(f);
  }
    
}

void* FilterD(void* parm) {
    
    ThreadData* data; 
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv"; 
    FILE* f;
    
    data = (ThreadData*)parm;
    
    data->ThreadOrders = 0;
    data->ThreadRevenue = 0;
    data->ThreadProfit = 0;
    

    for (int i = data->startFile; i < data->endFile; i++) {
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
            
            
        while (fscanf(f, "%*c%59[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%lf,%*[^,],%lf%*c", SalesChannel, &RowRevenue, &RowProfit) != EOF) {
            
            if (strcmp(data->subFilter, SalesChannel) == 0) {
                data->ThreadOrders++;
                data->ThreadRevenue += RowRevenue;
                data->ThreadProfit += RowProfit;
            }
        }
            
        fclose(f);
  }
    
}

