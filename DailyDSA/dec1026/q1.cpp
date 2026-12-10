// 1. Greater By At Least D (Medium)
// Builds on: stack_queue/monotonic/NumberofNGE.cpp (pushed 2026-12-08: merge sort counting greater elements to the right)

// Pattern to recall: count cross pairs during merge sort, but with a separate two-pointer counting pass before the merge.

// Problem. Given an array a of n integers, an integer D, and q query indices. For a query index i, report how many indices j > i satisfy a[j] - a[i] >= D.

// Input

// Line 1: n D
// Line 2: n integers a[0..n-1]
// Line 3: q
// Line 4: q indices (0-based)

// Output: q space-separated integers, answer for each query in order.

// Constraints

// 1 ≤ n, q ≤ 10^5
// -10^9 ≤ a[i] ≤ 10^9
// 0 ≤ D ≤ 2·10^9 (watch overflow)
// Target O(n log n). O(n²) will TLE.

// Sample 1

// 5 3
// 3 1 6 2 8
// 3
// 0 1 3

// Output: 2 2 1

// Sample 2 (D = 0 means equal values count)

// 3 0
// 5 5 5
// 3
// 0 1 2

// Output: 2 1 0




#include<bits/stdc++.h>
using namespace std;


void merge(vector <pair<long long,int>>&arr, int left,int mid, int right, long long D, vector <int> &ans) {
	int j = mid+1;

	for (int i = left ; i <= mid; i++) {
		while (j<=right && arr[j].first < arr[i].first + D) {
			j++;
		}
		ans[arr[i].second] += (right - j + 1);
	}

	vector <pair<long long, int>>temp;
	temp.reserve(right-left+1);
	int p1 = left;
	int p2 = mid+1;

	while (p1 <= mid && p2 <= right)  {
		if (arr[p1].first <= arr[p2].first) {
			temp.push_back(arr[p1++]);
		} else {
			temp.push_back(arr[p2++]);
		}
	}
	while (p1 <= mid) temp.push_back(arr[p1++]);
	while (p2 <= right) temp.push_back(arr[p2++]);

	for (int k = 0 ; k < temp.size() ; k++) {
		arr[left+k] = temp[k];
	}


}

void mergeS(vector <pair<long long, int>> &arr, int left, int right, long long D, vector <int> &ans) {
	if (left >= right) return;
	int mid = left + (right-left)/2;

	mergeS(arr,left,mid,D,ans);
	mergeS(arr,mid+1,right,D,ans);
	merge(arr,left,mid,right,D,ans);

}



int main() {
	int n;
	long long D;
	cin>>n>>D;
	vector <pair <long long, int>> v(n);

	for (int i = 0 ; i < v.size() ; i++) {
		cin>> v[i].first;
		v[i].second = i;
	}

	vector <int> ans(n,0);

	mergeS(v,0,n-1,D,ans);



	int q;
	cin>>q;

	for (int i = 0; i < q; i++) {
		int idx;
		cin >> idx;
		cout << ans[idx] << (i + 1 == q ? "" : " ");
	}
	cout << "\n";

	return 0;

}
