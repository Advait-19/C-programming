#include <stdio.h>

void merge(int arr[], int low, int mid, int high){
    int i = low , j = mid + 1;
    int k = low;
    int n = high - low + 1;
    int c[n];
    while ( i<=mid && j<=high){
        if(arr[i] < arr[j]){
            c[k] = arr[i];
            k++, i++;
        }else{
            c[k] = arr[j];
            k++, j++;
        }
    }
    if(i <= mid){
        for(int q=i; q<=mid; q++){
            c[k] = arr[q];
            k++;
        }
    }
    else{
        for(int q=j; q<=high; q++){
            c[k] = arr[q];
            k++;
        }
    }
    for(int q=low; q<=high; q++){
            arr[q] = c[q];
        }
    
}

void mergeSort(int arr[], int low, int high){
    if(low < high){
        int mid = (low + high)/2;
        mergeSort(arr,low,mid);
        mergeSort(arr,mid+1,high);
        merge(arr,low,mid,high);
    } 
}

int main(){
    int n;
    printf("Enter size:");
    scanf("%d", &n);
    int arr[n];
    printf("Enter elements: ");
    for(int i=0;i<n;i++)
        scanf("%d", &arr[i]);
    
    mergeSort(arr, 0, n - 1);

    printf("Sorted array:");
    for(int i=0;i<n;i++)
        printf("%d ", arr[i]);

    return 0;
}