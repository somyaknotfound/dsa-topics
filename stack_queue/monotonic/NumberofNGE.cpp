class Solution {
  public:
    void mergeSort(vector <pair<int,int>> &arr , int left, int right , vector<int>& count) {
        if (left>=right) return;

        int mid = left + (right-left) /2;

        mergeSort(arr,left,mid , count);
        mergeSort(arr,mid+1,right , count);
        merge(arr,left,mid,right , count);

    }

    void merge(vector <pair<int,int>>& arr , int left, int mid , int right , vector<int>& count) {
        vector <pair<int,int>> temp;
        int i = left;
        int j = mid+1;

        while (i<=mid && j <= right) {
            if (arr[i].first < arr[j].first) {
                count[arr[i].second] += (right-j+1);
                temp.push_back(arr[i++]);
            } else {
                temp.push_back(arr[j++]);
            }
        }

        while (i<= mid) temp.push_back(arr[i++]);
        while (j<= right) temp.push_back(arr[j++]);


        for (int k = 0 ; k< temp.size() ; k++) {
            arr[left+k] = temp[k];
        }
    }





    vector<int> countGreater(vector<int> &arr, vector<int> &indices) {
        // code here
        int n = arr.size();
        vector <pair<int,int>> cgreater(n);
        vector <int> count(n,0);
        
        for (int i = 0 ; i < n ; i++) {
            cgreater[i]  = {arr[i],i};
        }
        mergeSort(cgreater , 0 , n-1 , count);
        
        vector <int> ans(indices.size());
        
        for (int i = 0 ; i < indices.size() ; i++) {
            ans[i] = count[indices[i]];
        }
        
        return ans;




    }
};
