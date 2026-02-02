#include <iostream>
#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    int mctFromLeafValues(vector<int>& arr) {
        stack<int>st;
        int n = arr.size();
        int ans = 0;
        for (int i = 0; i < n; i++) {
            while (!st.empty() and st.top() < arr[i]) {
                int x = st.top();
                st.pop();
                if (!st.empty()) ans += x * min(st.top(), arr[i]);
                else ans += x * arr[i];
            }
            st.push(arr[i]);
        }
        while (st.size() != 1) {
            int x = st.top();
            st.pop();
            ans += x * st.top();
        }
        return ans;
    }
};

int main()
{
    vector<int> arr = { 6, 2, 4 };
    Solution solution;
    cout << solution.mctFromLeafValues(arr);
}