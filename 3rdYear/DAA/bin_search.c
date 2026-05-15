#include <stdio.h>

int binary_search(int arr[], int low, int high, int key){

  if(low==high && arr[low]==key){
    return arr[low];
  }
  if(low == (high - 1){
    if(arr[low]==key){
      return arr[low];
    }else{
      return arr[high];
    }
  }
  else{
      int mid = ((low + high) - low) / 2;
      if(key==arr[mid]){
        return arr[mid];
      }else if(key > arr[mid]){
        binary_search(arr, mid+1, high, key);
      }else{
        binary_search(arr, low, mid-1, key);
      }
  }
  return -1;
}


int main(){
    int n,key;
    printf("Enter size:");
    scanf("%d", &n);
    int arr[n];
    printf("Enter elements(in sorted order):\n");
    for(int i=0;i<n;i++)
        scanf("%d", &arr[i]);

    printf("Enter element to be found:");
    scanf("%d", &key);
    int found = binary_search(arr, 0, n - 1, key);

    if(found!=-1){
      printf("Element found");
    }
    else{
      printf("Element not found");
    }

    return 0;
}
