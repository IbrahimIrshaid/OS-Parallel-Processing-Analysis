#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void FilterA ();
void FilterB ();
void FilterC ();
void FilterD ();

int main () {

    char filter;
    printf("Naive Approach:\n\n");
    printf("Enter Filter:\na.Region\nb.Country\nc.Item Type\nd.Sales Channel\n");//menu to chose a filter
    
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
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv";//base file location/name
    FILE* f;
    int TotalOrdersNo = 0;
    double TotalRevenue = 0;
    double TotalProfit = 0;
    
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);// start of timer
    //looping through the files 
    for (int i = 0; i < 20; i++) {
        fileName[24] = incrementedChar;//char changed in files
        f = fopen(fileName, "r");
        //exiting if a file did not open
        if (f == NULL) {
            printf("Failed To Open File: %s\n", fileName);
            return;
        }
        
        printf("FILE: %s Opened Successfully\n", fileName);
        
        char Region[60];
        double RowRevenue;
        double RowProfit;
        
        //removing the first row
        char line[1024];  
        fgets(line, sizeof(line), f);
        
        //scanning the needed columns from the csv file using scanf & regix and skipping the unnecessary ones
        while (fscanf(f, "%*c%59[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%*[^,],%lf,%*[^,],%lf%*c", Region, &RowRevenue, &RowProfit) != EOF) {
        
            //updating the values if the sub-filter satisfied 
            if (strcmp(subFilter, Region) == 0) {
                TotalOrdersNo++;
                TotalRevenue += RowRevenue;
                TotalProfit += RowProfit;
            }
        }
        
        fclose(f);
        incrementedChar++;//incrementing the ASSCI value to move to the next file
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);//end of timer 

    double elapsed = (end.tv_sec - start.tv_sec)
                   + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n", TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    //printing the results into the results file
    FILE* R = fopen("./files/results.txt", "a");
    
    fprintf(R,"\nNaive Approach - Filter: a - SubFilter: %s\nResults:\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n",subFilter, TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    fclose(R);
    
}

void FilterB() {

    char subFilter[60];
    printf("Enter Country:\n");
    scanf("%59s", subFilter);
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv"; 
    FILE* f;
    
    int TotalOrdersNo = 0;
    double TotalRevenue = 0;
    double TotalProfit = 0;
    
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    for (int i = 0; i < 20; i++) {
        fileName[24] = incrementedChar;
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
        
            //printf("%s", Country);
        
            if (strcmp(subFilter, Country) == 0) {
                TotalOrdersNo++;
                TotalRevenue += RowRevenue;
                TotalProfit += RowProfit;
            }
        }
        
        fclose(f);
        incrementedChar++;
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed = (end.tv_sec - start.tv_sec)
                   + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n", TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    FILE* R = fopen("./files/results.txt", "a");
    
    fprintf(R,"\nNaive Approach - Filter: b - SubFilter: %s\nResults:\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n",subFilter, TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    fclose(R);
}

void FilterC() {

    char subFilter[60];
    printf("Enter ItemType:\n");
    scanf("%59s", subFilter);
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv"; 
    FILE* f;
    
    int TotalOrdersNo = 0;
    double TotalRevenue = 0;
    double TotalProfit = 0;
    
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    for (int i = 0; i < 20; i++) {
        fileName[24] = incrementedChar;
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
                TotalOrdersNo++;
                TotalRevenue += RowRevenue;
                TotalProfit += RowProfit;
            }
        }
        
        fclose(f);
        incrementedChar++;
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed = (end.tv_sec - start.tv_sec)
                   + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n", TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    FILE* R = fopen("./files/results.txt", "a");
    
    fprintf(R,"\nNaive Approach - Filter: c - SubFilter: %s\nResults:\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n",subFilter, TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    fclose(R);
}

void FilterD() {

    char subFilter[60];
    printf("Enter SalesChannel:\n");
    scanf("%59s", subFilter);
    
    char incrementedChar = 'a';
    char fileName[] = "./files/sales-data-1M/xaa.csv"; 
    FILE* f;
    
    int TotalOrdersNo = 0;
    double TotalRevenue = 0;
    double TotalProfit = 0;
    
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    
    for (int i = 0; i < 20; i++) {
        fileName[24] = incrementedChar;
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
                TotalOrdersNo++;
                TotalRevenue += RowRevenue;
                TotalProfit += RowProfit;
            }
        }
        
        fclose(f);
        incrementedChar++;
    }
    
    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed = (end.tv_sec - start.tv_sec)
                   + (end.tv_nsec - start.tv_nsec) / 1e9;
    
    printf("\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n", TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    FILE* R = fopen("./files/results.txt", "a");
    
    fprintf(R,"\nNaive Approach - Filter: d - SubFilter: %s\nResults:\nFinal Total Orders: %d\nTotal Revenue: %f\nTotal Profit: %f\nTime Elapsed: %f\n",subFilter, TotalOrdersNo, TotalRevenue, TotalProfit, elapsed);
    
    fclose(R);
}

